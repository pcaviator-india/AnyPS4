#ifndef ELFPATCHER_WINDOWS_WINDOWSELFPATCHER_HPP
#define ELFPATCHER_WINDOWS_WINDOWSELFPATCHER_HPP

#include <elfpatcher/general/IElfPatcher.hpp>
#include <optional>
#include <functional>
#include <filesystem>
#include <optional>
#include <vector>

namespace Elfpatcher::Windows {

class WindowsEntryStub;
struct PeImport;
struct PeSection;

class WindowsPePatcher : public IElfPatcher {
public:
    explicit WindowsPePatcher(bool windowsGui = false, std::optional<std::vector<std::uint8_t>> icon = std::nullopt, std::filesystem::path iconName = "icon0.png", std::function<void(std::uint64_t, std::uint64_t)> progress = {}, std::optional<std::uint64_t> fixedBase = std::nullopt, bool traceImports = false);
    const std::string& GetDiagnostics() const;

    std::vector<std::uint8_t> Patch(std::vector<std::uint8_t> sourceElf, const std::vector<Domain::ProgramHeader>& originalHeaders, const Domain::SysVDynamicSection& dynamicSection, std::uint64_t originalPltGotVaddr, const std::string& runPath, bool lazyBinding, bool dependencyDiagnostics, const std::vector<Codegen::TrampolineSite>& trampolines, bool ps4Mode = false) override;

private:
    std::function<void(std::uint64_t, std::uint64_t)> progress;
    bool windowsGui;
    std::optional<std::vector<std::uint8_t>> icon;
    std::string diagnostics;
    std::filesystem::path iconName;
    std::optional<std::uint64_t> fixedBase;
    bool traceImports;

    // PLT thunk patching
    struct PltThunkInfo {
        std::uint32_t offsetInText;
        std::uint32_t importIndex;
        std::array<std::uint8_t, 16> originalBytes;
    };
    std::vector<PltThunkInfo> findPltThunksInElf(const std::vector<std::uint8_t>& sourceElf,
                                                 const std::vector<Domain::ProgramHeader>& headers,
                                                 const Domain::SysVDynamicSection& dynamicSection) const;
    void patchPltThunks(std::vector<PeSection>& sections, const WindowsEntryStub& entry,
                        const std::vector<PeImport>& imports, const std::uint32_t textRva,
                        const std::vector<PltThunkInfo>& pltThunks) const;
};

}

#endif
