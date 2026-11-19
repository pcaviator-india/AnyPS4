with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\relinker\src\pipeline\RelinkerPipeline.cpp', 'r') as f:
    lines = f.readlines()

# Find the extractRela lambda start
start_line = -1
for i, line in enumerate(lines):
    if 'auto extractRela = [&](const FileByteOffset relaOff, const ByteCount relaSize) {' in line:
        start_line = i
        break

if start_line == -1:
    print('Start not found')
    exit(1)

print(f'Found lambda start at line {start_line + 1}')

# Find the end of the lambda (};) and the two extractRela calls
brace_count = 0
in_lambda = False
end_line = -1
for i in range(start_line, len(lines)):
    line = lines[i]
    for ch in line:
        if ch == '{':
            brace_count += 1
            in_lambda = True
        elif ch == '}':
            brace_count -= 1
            if brace_count == 0 and in_lambda:
                in_lambda = False
                end_line = i
                break
    if end_line != -1:
        break

if end_line == -1:
    print('Lambda end not found')
    exit(1)

print(f'Found lambda end at line {end_line + 1}')

# Check for the two extractRela calls after the lambda
call1_line = -1
call2_line = -1
for i in range(end_line + 1, min(end_line + 10, len(lines))):
    if 'extractRela(dynRelaOffset, dynRelaSize);' in lines[i]:
        call1_line = i
    elif 'extractRela(dynJmpRelOffset, dynJmpRelSize);' in lines[i]:
        call2_line = i

print(f'Call1 at line {call1_line + 1}, Call2 at line {call2_line + 1}')

if call1_line == -1 or call2_line == -1:
    print('Calls not found')
    exit(1)

# Replace from start_line to call2_line inclusive
new_code = '''auto extractRela = [&](const FileByteOffset relaOff, const ByteCount relaSize, std::size_t entrySize) {
        for (ByteCount off = 0; relaSize >= entrySize && off <= relaSize - entrySize; off += entrySize) {
            const FileByteOffset pos = relaEntryPos(relaOff, off);

            std::uint64_t rOffset = 0, rInfo = 0;
            std::int64_t rAddend = 0;
            std::memcpy(&rOffset, raw.data() + pos, 8);
            std::memcpy(&rInfo, raw.data() + pos + 8, 8);
            if (entrySize == 24) {
                std::memcpy(&rAddend, raw.data() + pos + 16, 8);
            } else {
                // REL format: addend is at the target location in the binary
                rAddend = Io::ReadU64(raw, static_cast<FileByteOffset>(rOffset));
            }

            const std::uint32_t symIdx = static_cast<std::uint32_t>(rInfo >> 32);
            const std::uint32_t relType = static_cast<std::uint32_t>(rInfo & 0xffffffff);

            if (relType == R_X86_64_NONE)
                continue;

            if (relType == 8) {
                if (!Cli::g_isPs4Mode && symIdx != 0 && !isZeroSectionSymbol(symIdx))
                    throw RelinkerException("RELATIVE relocation has a nonzero symbol index", pos);
                continue;
            }

            if (isTlsRelocation(relType) && (symIdx == 0 || definedTlsSymbol(symIdx, pos)))
                continue;

            const FileByteOffset symOff = symbolEntryPos(symIdx);

            std::uint32_t nameOff = 0;
            std::memcpy(&nameOff, raw.data() + symOff, 4);

            const auto name = readCStr(nameOff);
            if (!Cli::g_isPs4Mode && name.empty() && (raw.size() - symOff < symEntSize
                                 || std::any_of(raw.begin() + static_cast<std::ptrdiff_t>(symOff), raw.begin() + static_cast<std::ptrdiff_t>(symOff + symEntSize),
                                                 [](const std::uint8_t byte) { return byte != 0; })))
                throw RelinkerException("Unnamed import symbol is not a null symbol entry", symOff);
            const bool weak = (raw[symOff + 4] >> 4) == STB_WEAK;
            const bool function = (raw[symOff + 4] & 15) == STT_FUNC;
            nidRefs.push_back({name, Domain::ImportModule(name, importModules, neededLibraries), relType, pos, rOffset, rAddend, weak, function});
        }
    };

    extractRela(dynRelaOffset, dynRelaSize, relaEntSize);
    extractRela(dynJmpRelOffset, dynJmpRelSize, jmpRelEntSize);
'''

new_lines = new_code.splitlines(keepends=True)

# Replace
result_lines = lines[:start_line] + new_lines + lines[call2_line + 1:]

with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\relinker\src\pipeline\RelinkerPipeline.cpp', 'w') as f:
    f.writelines(result_lines)

print('Replacement successful!')