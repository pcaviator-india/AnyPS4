#include <elfpatcher/windows/WindowsElfPatcher.hpp>
#include <elfpatcher/windows/WindowsEntryStubBuilder.hpp>
#include <elfpatcher/windows/WindowsIconResourceBuilder.hpp>
#include <elfpatcher/windows/WindowsLoadImage.hpp>
#include <elfpatcher/windows/WindowsPeWriter.hpp>
#include <elfpatcher/windows/WindowsRelocationBuilder.hpp>
#include <elfpatcher/windows/WindowsTlsBuilder.hpp>
#include <elfpatcher/windows/WindowsTrampolineBuilder.hpp>
#include <io/BufferUtils.hpp>
#include <filesystem>
#include <utility>
#include <set>
#include <unordered_map>
#include <cstring>
#include <array>



namespace Elfpatcher::Windows {

namespace {

void writeGotStub(std::vector<PeSection>& sections, const std::uint32_t targetRva, const std::uint32_t stubRva, const std::uint64_t imageBase) {
    for (auto& section : sections) {
        if (section.Data.size() < 8 || targetRva < section.Rva || targetRva - section.Rva > section.Data.size() - 8)
            continue;
        Io::WriteU64(section.Data, targetRva - section.Rva, imageBase + stubRva);
        return;
    }
    throw Domain::RelinkerException("Lazy import GOT slot is not contained in any section", targetRva);
}

}

WindowsPePatcher::WindowsPePatcher(const bool windowsGui, std::optional<std::vector<std::uint8_t>> icon, std::filesystem::path iconName, std::function<void(std::uint64_t, std::uint64_t)> progress, const std::optional<std::uint64_t> fixedBase, const bool traceImports) : progress(std::move(progress)), windowsGui(windowsGui), icon(std::move(icon)), iconName(std::move(iconName)), fixedBase(fixedBase), traceImports(traceImports) {
    if (fixedBase && (*fixedBase < 0x20000 || *fixedBase > 0x7fffffff0000 || (*fixedBase & 0xffff) != 0))
        throw Domain::RelinkerException("Invalid fixed Windows guest image base");
}

const std::string& WindowsPePatcher::GetDiagnostics() const { return diagnostics; }

std::vector<std::uint8_t> WindowsPePatcher::Patch(std::vector<std::uint8_t> sourceElf, const std::vector<Domain::ProgramHeader>& originalHeaders, const Domain::SysVDynamicSection& dynamicSection, const std::uint64_t originalPltGotVaddr, const std::string& runPath, const bool lazyBinding, const bool dependencyDiagnostics, const std::vector<Codegen::TrampolineSite>& trampolines, bool /*ps4Mode*/) {
    const auto report = [&](std::uint64_t completed) { if (progress) progress(completed, 10000); };
    report(0);
    diagnostics.clear();
    WindowsLoadImage image(sourceElf, originalHeaders, true, fixedBase ? *fixedBase - LoadRva : ImageBase);
    if (originalPltGotVaddr != 0)
        image.GetRva(originalPltGotVaddr, 8);
    report(500);
    const WindowsRelocationBuilder relocationBuilder;
    auto relocations = relocationBuilder.Apply(image, dynamicSection, originalHeaders);
    report(1000);
    auto sections = image.BuildSections();
    report(1500);
    std::array<PeDirectory, 16> directories{};
    auto nextRva = image.GetEndRva();
    bool hasProcessParameters = false;
    for (const auto& header : originalHeaders) {
        if (header.Type != 0x61000001) continue;
        if (hasProcessParameters || header.FileSize < 0x40) throw Domain::RelinkerException("Invalid process parameter segment");
        hasProcessParameters = true;
        std::vector<std::uint8_t> metadata(8);
        Io::WriteU32(metadata, 0, image.GetRva(header.MappedAddress, header.FileSize));
        Io::WriteU32(metadata, 4, CheckedRva(header.FileSize));
        sections.push_back({".procpar", nextRva, SectionRead | 0x40u, std::move(metadata)});
        nextRva = AlignRva(nextRva + sections.back().Data.size());
    }
    for (const auto& header : originalHeaders) {
        if (header.Type != 0x6474e550) continue;
        std::vector<std::uint8_t> metadata(4);
        Io::WriteU32(metadata, 0, image.GetRva(header.MappedAddress, header.FileSize));
        sections.push_back({".ehmeta", nextRva, SectionRead | 0x40u, std::move(metadata)});
        nextRva = AlignRva(nextRva + sections.back().Data.size());
    }
    directories[9] = WindowsTlsBuilder().Build(sourceElf, originalHeaders, image, sections, relocations.BaseRelocations, nextRva, nullptr, [&](auto completed, auto total) { report(1500 + 6500 * completed / total); });
    report(8000);
    WindowsTrampolineBuilder().Build(trampolines, image, sections, nextRva);
    const WindowsImportBuilder importBuilder;
    auto nativeImports = importBuilder.Build(nextRva);
    directories[1] = nativeImports.Directory;
    directories[12] = nativeImports.AddressTable;
    nextRva = AlignRva(nextRva + nativeImports.Section.Data.size());
    auto libraries = importBuilder.ReadLibraries(dynamicSection);
    std::vector<std::string> guestPaths;
    for (std::size_t index = 0; index < dynamicSection.GuestModules.size(); ++index) {
        const auto& module = dynamicSection.GuestModules[index];
        guestPaths.push_back(module.Path);
        for (const auto& import : module.Imports) {
            relocations.Imports.push_back({import.Name, import.TargetRva, import.Addend, static_cast<std::int32_t>(index), import.RelocationType, import.Library});
            relocations.Imports.back().Function = import.Function;
        }
    }
    libraries.insert(libraries.begin(), guestPaths.begin(), guestPaths.end());

    // Option A: Load all PRXs from runPath directory (matching AnyPS5's "OS loader binds imports by NID")
    // runPath defaults to "$ORIGIN/libs" which resolves at runtime to <exe_dir>/libs/.
    // At build time, strip $ORIGIN/ prefix and scan the remaining path.
    {
        std::string scanPath = runPath;
        if (scanPath == "$ORIGIN" || scanPath.starts_with("$ORIGIN/") || scanPath.starts_with("$ORIGIN\\")) {
            scanPath = scanPath.substr(scanPath.find_first_not_of("$ORIGIN/\\"));
        }
        if (scanPath.empty()) scanPath = ".";
        std::filesystem::path libsDir(scanPath);
        if (std::filesystem::exists(libsDir) && std::filesystem::is_directory(libsDir)) {
            std::set<std::string> existingStems;
            for (const auto& lib : libraries) {
                existingStems.insert(std::filesystem::path(lib).stem().string());
            }
            int count = 0;
            for (const auto& entry : std::filesystem::directory_iterator(libsDir)) {
                if (entry.is_regular_file() && entry.path().extension() == ".prx") {
                    const auto stem = entry.path().stem().string();
                    if (!existingStems.contains(stem)) {
                        libraries.push_back(entry.path().filename().string());
                        count++;
                    }
                }
            }
        }
    }

    if (dependencyDiagnostics)
        for (const auto& import : relocations.Imports) diagnostics += import.Name + '\n';
    report(8500);
    const auto imageEntryRva = image.GetEntryRva();
    constexpr std::uint64_t LoadRva = 0x10000;
    const auto firstAddr = image.GetFirstAddress();
    const auto ps4EntryVa = imageEntryRva - LoadRva + firstAddr;
    const auto delta = image.GetImageBase() + LoadRva - firstAddr;
    const auto entryBytes = image.ReadBytes(ps4EntryVa, 16);
    auto entry = WindowsEntryStubBuilder().Build(nextRva, imageEntryRva, nativeImports, libraries, relocations.Imports, runPath, lazyBinding, dependencyDiagnostics, dynamicSection.GuestModules, dynamicSection.UnmatchedImportModules, traceImports,
ps4EntryVa, delta, entryBytes);
    report(9000);
    directories[3] = entry.ExceptionDirectory;
    const auto entryRva = entry.Code.Rva;
    nextRva = AlignRva(entry.Code.Rva + entry.Code.Data.size());
    sections.push_back(std::move(nativeImports.Section));
    sections.push_back(std::move(entry.Data));
    sections.push_back(std::move(entry.Code));

    // Patch PLT thunks in the code section to jump to Windows import thunks
    const auto pltThunks = findPltThunksInElf(sourceElf, originalHeaders, dynamicSection);
    const auto textRva = image.GetRva(image.GetFirstAddress(), 1);
    patchPltThunks(sections, entry, relocations.Imports, textRva, pltThunks);

    for (const auto& lazyStub : entry.LazyStubs) {
        writeGotStub(sections, lazyStub.TargetRva, lazyStub.StubRva, image.GetImageBase());
        relocations.BaseRelocations.push_back(lazyStub.TargetRva);
    }
    auto relocationData = fixedBase ? std::vector<std::uint8_t>{} : relocationBuilder.BuildBaseRelocations(relocations.BaseRelocations);
    if (!relocationData.empty()) {
        directories[5] = {nextRva, CheckedRva(relocationData.size())};
        sections.push_back({".reloc", nextRva, SectionRead | 0x02000040u, std::move(relocationData)});
        nextRva = AlignRva(nextRva + sections.back().Data.size());
    }
    directories[2] = icon ? WindowsIconResourceBuilder().Build(*icon, iconName, sections, nextRva) : PeDirectory{};
    report(9500);
    auto result = WindowsPeWriter().Write(sections, entryRva, directories, windowsGui, fixedBase ? std::optional<std::uint64_t>(image.GetImageBase()) : std::nullopt, false);
    report(10000);
    return result;
}



// PLT thunk scanning and patching
std::vector<WindowsPePatcher::PltThunkInfo> WindowsPePatcher::findPltThunksInElf(
    const std::vector<std::uint8_t>& sourceElf,
    const std::vector<Domain::ProgramHeader>& headers,
    const Domain::SysVDynamicSection& dynamicSection) const {
    std::vector<PltThunkInfo> result;

    // Build map of GOT entry addresses from JMPREL table (RelaPltData)
    std::unordered_map<std::uint64_t, std::uint32_t> gotToImportIndex;
    const auto& relaPlt = dynamicSection.RelaPltData;
    if (relaPlt.size() % 24 == 0) {
        for (std::size_t offset = 0; offset + 24 <= relaPlt.size(); offset += 24) {
            const std::uint64_t rOffset = Io::ReadU64(relaPlt, offset);
            const std::uint64_t rInfo = Io::ReadU64(relaPlt, offset + 8);
            const std::uint32_t symbol = static_cast<std::uint32_t>(rInfo >> 32);
            const std::uint32_t type = static_cast<std::uint32_t>(rInfo & 0xffffffff);
            if (type == 7) {  // JUMP_SLOT
                gotToImportIndex[rOffset] = symbol;
            }
        }
    }

    // Find the first PT_LOAD segment with execute permission (text segment)
    for (const auto& header : headers) {
        if (header.Type != 1) continue;  // PT_LOAD
        if ((header.Flags & 1) == 0) continue;  // Not executable

        const std::uint8_t* textData = sourceElf.data() + header.Offset;
        std::size_t textSize = header.FileSize;
        std::uint64_t textVAddr = header.MappedAddress;

        // Scan for PLT thunk pattern: FF 25 <disp32> 68 <index> E9 <disp32>
        for (std::size_t offset = 0; offset + 15 < textSize; ++offset) {
            if (textData[offset] != 0xFF || textData[offset + 1] != 0x25) continue;
            if (textData[offset + 6] != 0x68 || textData[offset + 11] != 0xE9) continue;

            // Calculate the GOT entry address this thunk points to
            std::int32_t disp32;
            std::memcpy(&disp32, textData + offset + 2, 4);
            std::uint64_t gotAddr = textVAddr + offset + 6 + static_cast<std::int64_t>(disp32);

            // Look up the import index for this GOT entry
            auto it = gotToImportIndex.find(gotAddr);
            if (it == gotToImportIndex.end()) continue;

            PltThunkInfo info;
            info.offsetInText = static_cast<std::uint32_t>(offset);
            info.importIndex = it->second;
            std::memcpy(info.originalBytes.data(), textData + offset, 16);
            result.push_back(info);
        }
        break;  // Only scan the first executable PT_LOAD
    }

    return result;
}

void WindowsPePatcher::patchPltThunks(std::vector<PeSection>& sections, const WindowsEntryStub& entry,
                                      const std::vector<PeImport>& imports, const std::uint32_t textRva,
                                      const std::vector<PltThunkInfo>& pltThunks) const {
    // Build map from import index to Windows thunk RVA
    std::unordered_map<std::uint32_t, std::uint32_t> importIndexToThunk;
    for (std::size_t i = 0; i < entry.LazyStubs.size() && i < imports.size(); ++i) {
        importIndexToThunk[static_cast<std::uint32_t>(i)] = entry.LazyStubs[i].StubRva;
    }

    // Find the .elf0 section (code section)
    PeSection* textSection = nullptr;
    for (auto& section : sections) {
        if (section.Rva == textRva) {
            textSection = &section;
            break;
        }
    }
    if (!textSection) return;

    auto& code = textSection->Data;
    if (code.size() < 16) return;

    // For each validated PLT thunk: restore original bytes, then patch to jump to Windows thunk
    for (const auto& thunk : pltThunks) {
        auto it = importIndexToThunk.find(thunk.importIndex);
        if (it == importIndexToThunk.end()) continue;

        std::uint32_t thunkRva = it->second;
        std::uint32_t pltThunkRva = textRva + thunk.offsetInText;

        // Verify the thunk location is within the section
        if (pltThunkRva + 15 >= textSection->Rva + code.size()) continue;
        std::size_t sectionOffset = static_cast<std::size_t>(pltThunkRva - textSection->Rva);
        if (sectionOffset + 15 >= code.size()) continue;

        // Restore original thunk bytes (in case they were corrupted by relocation builder)
        std::memcpy(code.data() + sectionOffset, thunk.originalBytes.data(), 16);

        // Verify it has the expected PLT pattern after restoration
        if (code[sectionOffset] != 0xFF || code[sectionOffset + 1] != 0x25) continue;
        if (code[sectionOffset + 6] != 0x68 || code[sectionOffset + 11] != 0xE9) continue;

        // Compute new displacement for direct JMP to Windows import thunk
        std::int64_t displacement = static_cast<std::int64_t>(thunkRva) - 
                                     (static_cast<std::int64_t>(pltThunkRva) + 5);
        if (displacement < std::numeric_limits<std::int32_t>::min() ||
            displacement > std::numeric_limits<std::int32_t>::max()) {
            continue;
        }

        // Patch: E9 <disp32> 90 90 90 90 90 90 90 90 90 90
        std::uint8_t patch[16] = {0xE9,
            static_cast<std::uint8_t>(displacement & 0xFF),
            static_cast<std::uint8_t>((displacement >> 8) & 0xFF),
            static_cast<std::uint8_t>((displacement >> 16) & 0xFF),
            static_cast<std::uint8_t>((displacement >> 24) & 0xFF),
            0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

        std::memcpy(code.data() + sectionOffset, patch, 16);
    }
}

}
