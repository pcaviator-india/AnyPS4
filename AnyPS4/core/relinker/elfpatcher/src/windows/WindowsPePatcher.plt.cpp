// Scan the original ELF text segment for PLT thunks and validate them against the JMPREL table.
// Also save the original thunk bytes for later restoration.
struct PltThunkInfo {
    std::uint32_t offsetInText;  // Offset within text segment
    std::uint32_t importIndex;   // Import index from JMPREL table
    std::array<std::uint8_t, 16> originalBytes;  // Original thunk bytes for restoration
};

std::vector<PltThunkInfo> findPltThunksInElf(const std::vector<std::uint8_t>& sourceElf,
                                             const std::vector<Domain::ProgramHeader>& headers,
                                             const Domain::SysVDynamicSection& dynamicSection) {
    std::vector<PltThunkInfo> result;

    // Build map of GOT entry addresses from JMPREL table (RelaPltData)
    // Each entry: r_offset = GOT entry address, symbol = import index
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
            // JMP [RIP+disp32] at offset: target = RIP + 6 + disp32
            // RIP = textVAddr + offset + 6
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

// Restore original PLT thunk bytes and patch them to jump to Windows import thunks.
void patchPltThunks(std::vector<PeSection>& sections, const WindowsEntryStub& entry,
                    const std::vector<PeImport>& imports, const std::uint32_t textRva,
                    const std::vector<PltThunkInfo>& pltThunks) {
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
            static_cast<std::uint8_t}((displacement >> 8) & 0xFF),
            static_cast<std::uint8_t}((displacement >> 16) & 0xFF),
            static_cast<std::uint8_t}((displacement >> 24) & 0xFF),
            0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};

        std::memcpy(code.data() + sectionOffset, patch, 16);
    }
}

}