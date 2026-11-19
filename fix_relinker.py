import re

with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\relinker\src\pipeline\RelinkerPipeline.cpp', 'r') as f:
    content = f.read()

# Use regex to find and replace the extractRela lambda and its calls
# Pattern matches from "auto extractRela = [&](const FileByteOffset relaOff, const ByteCount relaSize) {"
# to the closing "};" and the two extractRela calls

pattern = r'(auto extractRela = \[&\]\(const FileByteOffset relaOff, const ByteCount relaSize\) \{.*?\n    \};)'

# Find the lambda
match = re.search(r'auto extractRela = \[&\]\(const FileByteOffset relaOff, const ByteCount relaSize\) \{', content)
if match:
    start = match.start()
    # Find the end of the lambda (}; followed by newline and extractRela calls)
    brace_count = 0
    i = start
    in_lambda = False
    while i < len(content):
        if content[i:i+2] == '};' and not in_lambda:
            # Check if this is the lambda end
            end_lambda = i + 2
            # Find the extractRela calls after
            rest = content[end_lambda:]
            call_match = re.search(r'(\nextractRela\(dynRelaOffset, dynRelaSize\);\nextractRela\(dynJmpRelOffset, dynJmpRelSize\);)', rest)
            if call_match:
                end_calls = end_lambda + call_match.end(1)
                old_text = content[start:end_calls]
                
                new_text = '''auto extractRela = [&](const FileByteOffset relaOff, const ByteCount relaSize, std::size_t entrySize) {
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
    extractRela(dynJmpRelOffset, dynJmpRelSize, jmpRelEntSize);'''
                
                content = content[:start] + new_text + content[end_calls:]
                with open(r'c:\PersonalProjects\AnyPs4\AnyPS4\core\relinker\relinker\src\pipeline\RelinkerPipeline.cpp', 'w') as f:
                    f.write(content)
                print('Replacement successful!')
                break
        if content[i] == '{':
            brace_count += 1
            in_lambda = True
        elif content[i] == '}':
            brace_count -= 1
            if brace_count == 0:
                in_lambda = False
        i += 1
else:
    print('Pattern not found')