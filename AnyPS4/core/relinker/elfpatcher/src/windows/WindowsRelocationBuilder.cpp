#include <elfpatcher/windows/WindowsRelocationBuilder.hpp>
#include <elfpatcher/general/ElfConstants.hpp>
#include <io/BufferUtils.hpp>
#include <algorithm>
#include <bit>
#include <map>
#include <string>
#include <unordered_set>

namespace Cli {
extern bool g_isPs4Mode;
}

namespace Elfpatcher::Windows {

PeRelocations WindowsRelocationBuilder::Apply(WindowsLoadImage& image, const Domain::SysVDynamicSection& dynamicSection,
                                              const std::vector<Domain::ProgramHeader>& headers) const {
    if (dynamicSection.DynSymData.empty() || dynamicSection.DynSymData.size() % 24 != 0)
        throw Domain::RelinkerException("Invalid ELF dynamic symbol table size");
    PeRelocations result;
    std::map<std::uint64_t, std::uint64_t> ranges;
    const auto applyTable = [&](const std::vector<std::uint8_t>& table, const bool plt) {
        if (table.size() % 24 != 0)
            throw Domain::RelinkerException("Invalid ELF RELA table size");
        for (std::size_t offset = 0; offset < table.size(); offset += 24) {
            const auto target = Io::ReadU64(table, offset);
            const auto info = Io::ReadU64(table, offset + 8);
            const auto addend = Io::ReadU64(table, offset + 16);
            const auto type = static_cast<std::uint32_t>(info);
            const auto symbol = info >> 32;
            if ((plt && type != 7) || (type != 1 && type != 6 && type != 7 && type != 8 && type != 16 && type != 17 && type != 18))
                throw Domain::RelinkerException("Unsupported Windows relocation type " + std::to_string(type), target);
            const auto rva = image.GetRva(target, 8);
            const auto next = ranges.lower_bound(target);
            if ((next != ranges.end() && next->first < target + 8) || (next != ranges.begin() && std::prev(next)->second > target))
                throw Domain::RelinkerException("Overlapping ELF relocation targets", target);
            ranges.emplace(target, target + 8);
            if (type == 8) {
                if (symbol != 0)
                    throw Domain::RelinkerException("RELATIVE relocation has a symbol index", target);
                image.WritePointer(target, image.GetRelocatedAddress(addend));
                result.BaseRelocations.push_back(rva);
                continue;
            }
            if (type == 16 || type == 17 || type == 18) {
                if (Cli::g_isPs4Mode) {
                    image.WritePointer(target, addend);
                    result.BaseRelocations.push_back(image.GetRva(target, 8));
                    continue;
                }
                if (symbol != 0)
                    throw Domain::RelinkerException("Imported TLS relocation " + std::to_string(type) + " is not supported for this target", target);
                if (type == 16)
                    throw Domain::RelinkerException("Executable DTPMOD64 relocation is not supported for this target", target);
                const auto tls = std::find_if(headers.begin(), headers.end(), [](const auto& header) { return header.Type == 7; });
                if (tls == headers.end() || tls->MemorySize == 0)
                    throw Domain::RelinkerException("TLS relocation without a non-empty PT_TLS segment", target);
                const auto alignment = std::max<std::uint64_t>(tls->Alignment, 1);
                if (!std::has_single_bit(alignment) || tls->MemorySize > 0x7fff0000u)
                    throw Domain::RelinkerException("Invalid or unsupported ELF TLS layout", tls->Offset);
                image.RequireWritable(target, 8);
                image.WritePointer(target, type == 17 ? addend : addend - Io::AlignUp64(tls->MemorySize, alignment));
                continue;
            }
            if (symbol == 0) {
                // Absolute relocation (R_X86_64_64 or R_X86_64_GLOB_DAT with symbol index 0):
                // the addend is the absolute ELF virtual address. Relocate it if it falls
                // inside any PT_LOAD segment; otherwise leave it as-is (may be an external
                // absolute address that should not be patched).
                if (type == 1 || type == 6) {
                    try {
                        image.WritePointer(target, image.GetRelocatedAddress(addend));
                        result.BaseRelocations.push_back(rva);
                        continue;
                    } catch (const Domain::RelinkerException&) {
                        // Address not in any PT_LOAD segment — leave as-is
                    }
                }
                throw Domain::RelinkerException("Invalid import symbol index", target);
            }
            if (symbol >= dynamicSection.DynSymData.size() / 24)
                throw Domain::RelinkerException("Invalid import symbol index", target);
            const auto symbolOffset = static_cast<std::size_t>(symbol) * 24;
            if (Io::ReadU16(dynamicSection.DynSymData, symbolOffset + 6) != 0) {
                // Defined symbol — compute its Windows-relocated address and write it
                const auto symValue = Io::ReadU64(dynamicSection.DynSymData, symbolOffset + 8);
                image.WritePointer(target, image.GetRelocatedAddress(symValue) + addend);
                result.BaseRelocations.push_back(rva);
                continue;
            }
            const auto name = ReadString(dynamicSection.DynStrData, Io::ReadU32(dynamicSection.DynSymData, symbolOffset));
            if (name.empty() && dynamicSection.DynSymData[symbolOffset + 4] >> 4 != STB_WEAK)
                throw Domain::RelinkerException("Empty import symbol name", target);
            if (type != 1 && addend != 0)
                throw Domain::RelinkerException("GLOB_DAT/JUMP_SLOT relocation has a nonzero addend", target);
            image.RequireWritable(target, 8);
            if (name.empty()) {
                image.WritePointer(target, addend);
                continue;
            }
            image.WritePointer(target, 0);
            result.Imports.push_back({name, rva, addend});
            result.Imports.back().Weak = (dynamicSection.DynSymData[symbolOffset + 4] >> 4) == STB_WEAK;
            result.Imports.back().Function = type == 7 || (type == 6 && dynamicSection.FunctionImports.contains(target));
            if (const auto module = dynamicSection.ImportModules.find(target); module != dynamicSection.ImportModules.end())
                result.Imports.back().Library = module->second;
        }
    };
    applyTable(dynamicSection.RelaData, false);
    applyTable(dynamicSection.RelaPltData, true);

    // Targeted scan: only scan pages that contain references to known relocation targets.
    // This avoids scanning the entire image which can be slow.
    const auto& imageData = image.GetData();
    const auto firstAddr = image.GetFirstAddress();
    const auto readU64 = [](const std::uint8_t* ptr, std::size_t offset) -> std::uint64_t {
        const std::uint8_t* p = ptr + offset;
        return static_cast<std::uint64_t>(p[0]) |
               (static_cast<std::uint64_t>(p[1]) << 8) |
               (static_cast<std::uint64_t>(p[2]) << 16) |
               (static_cast<std::uint64_t>(p[3]) << 24) |
               (static_cast<std::uint64_t>(p[4]) << 32) |
               (static_cast<std::uint64_t>(p[5]) << 40) |
               (static_cast<std::uint64_t>(p[6]) << 48) |
               (static_cast<std::uint64_t>(p[7]) << 56);
    };

    // Collect all relocation target addresses (r_offset) from RELA tables
    std::unordered_set<std::uint64_t> relocationTargets;
    const auto collectTargets = [&](const std::vector<std::uint8_t>& table) {
        if (table.size() % 24 != 0) return;
        for (std::size_t offset = 0; offset + 24 <= table.size(); offset += 24) {
            const std::uint64_t rOffset = Io::ReadU64(table, offset);
            relocationTargets.insert(rOffset);
        }
    };
    collectTargets(dynamicSection.RelaData);
    collectTargets(dynamicSection.RelaPltData);

    // Build a set of pages that contain relocation targets
    std::unordered_set<std::uint64_t> targetPages;
    for (const auto target : relocationTargets) {
        targetPages.insert(target & ~0xfffu);
    }

    const auto scanSegment = [&](std::uint64_t segVAddr, std::uint64_t segSize, const std::uint8_t* segDataPtr) {
        // Only scan pages that might contain pointers to relocation targets
        for (std::uint64_t pageBase = 0; pageBase < segSize; pageBase += 0x1000) {
            const std::uint64_t pageVAddr = segVAddr + pageBase;
            if (!targetPages.contains(pageVAddr & ~0xfffu)) continue;
            
            const std::uint64_t pageEnd = std::min(pageBase + 0x1000, segSize);
            for (std::uint64_t offset = pageBase; offset + 8 <= pageEnd; offset += 8) {
                const std::uint64_t value = readU64(segDataPtr, offset);
                // Check if value is a known relocation target
                if (relocationTargets.contains(value)) {
                    const std::uint64_t targetVAddr = segVAddr + offset;
                    try {
                        const auto rva = image.GetRva(targetVAddr, 8);
                        result.BaseRelocations.push_back(rva);
                    } catch (const Domain::RelinkerException&) {
                        // Not in a mapped section, skip
                    }
                }
            }
        }
    };

    // Scan all PT_LOAD segments from headers
    for (const auto& segment : headers) {
        if (segment.Type != 1) continue; // PT_LOAD only
        const auto fileOffset = static_cast<std::size_t>(segment.Offset);
        const auto segDataPtr = imageData.data() + fileOffset;
        const auto segSize = static_cast<std::size_t>(segment.FileSize);
        scanSegment(segment.MappedAddress, segment.MemorySize, segDataPtr);
    }

    // Deduplicate base relocations
    std::sort(result.BaseRelocations.begin(), result.BaseRelocations.end());
    result.BaseRelocations.erase(std::unique(result.BaseRelocations.begin(), result.BaseRelocations.end()), result.BaseRelocations.end());

    return result;
}

std::vector<std::uint8_t> WindowsRelocationBuilder::BuildBaseRelocations(const std::vector<std::uint32_t>& targets) const {
    std::map<std::uint32_t, std::vector<std::uint16_t>> pages;
    for (const auto target : targets)
        pages[target & ~0xfffu].push_back(static_cast<std::uint16_t>(0xa000u | (target & 0xfffu)));
    std::vector<std::uint8_t> result;
    for (const auto& [page, entries] : pages) {
        Io::AppendU32(result, page);
        Io::AppendU32(result, CheckedRva(8 + (entries.size() + entries.size() % 2) * 2));
        for (const auto entry : entries)
            Io::AppendU16(result, entry);
        if (entries.size() % 2 != 0)
            Io::AppendU16(result, 0);
    }
    return result;
}

}
