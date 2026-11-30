# AnyPS4 Porting Toolchain - Phase 2 Plan

## Goal

Run `Limbo.PS4-PRELUDE` past ELF entry, load assets, initialise graphics and run on Windows.

## Current State (2026-11-30)

- Control reaches the ELF entry point (`Transferring control to ELF entry point`), all 128 PRXs load, Vulkan initializes, swapchain is created, threads are spawned, and flips are submitted under `trace_app.py`.
- `libc.prx` now commits `MEM_RESERVE` guest arena pages on demand via `GuestArenaCommit_nid_postfix` (with `VirtualAlloc` fallback), and provides `sceGnmDrawInitDefaultHardwareState350` (`yb2cRhagD1I`) and `sceGnmInsertPopMarker` (`7qZVNgEu+SY`).
- `libSceGnm` source (`GnmImpl.cpp` / `Export.cpp`) wires `sceGnmSubmitAndFlipCommandBuffers` to `VideoOutDriver::Get().SubmitFlip(...)`, though the original 163 KB `libSceGnm.prx` stub remains deployed because the full rebuild conflicted on `_ZN14VideoOutDriver10SubmitFlipEiiix`.
- Four reversible binary patches are applied to `C:\PS4\export_Limbo.PS4-PRELUDE\app.exe`: animation null-check (`0xcca0c`), 11× `movsxd → mov`, vector empty check (`0x10085e` → `0x1403a7da2`), and `GnmTexture_c` pool `malloc(0x28)` fallback (`0x1401c7861` → `0x1403a7dbb`).
- **Current blockers**:
  1. Direct execution (without `trace_app.py`) hits `STATUS_STACK_OVERFLOW` (`0xc00000fd`) at `rsp=0x403ff0` (`0x400000..0x610000` stack), unwinding to `.entry`'s `__except` handler and faulting at `0x400000` in `ntdll!__chkstk`; no visible window appears yet.
  2. Under `trace_app.py`, the hot vertex attribute loop at `0x14022f0df` / `0x14022f0e3` generates heavy AV redirects due to null/unmapped `rdx`.

## Root Causes and Status

| # | Item | Status |
|---|------|--------|
| 1 | Fake vtable / lazy stub displacement bug | [x] Fixed |
| 2 | VEH ABI and return value (shadow space, `CONTINUE_SEARCH`) | [x] Fixed |
| 3 | Heap allocator verification rejecting the default API | [x] Fixed |
| 4 | libc/libkernel symbol compatibility (`preserve_exports.txt`) | [x] Fixed |
| 5 | All 128 PRXs converted with exports | [x] Fixed |
| 6 | PRX inventory / gap analysis GUI tabs | [x] Done |
| 7 | **"Missing PT_LOAD segments" theory** | [x] **Disproved**: two PT_LOAD segments are normal; the ELF has no section headers, and the earlier crash addresses were produced by the VEH skipping RIP |
| 8 | VEH RIP-skip hacks and bogus `VirtualAlloc(0, 2^60)` page-0 map | [x] Removed (VEH now passes exceptions on) |
| 9 | **Unpatched PRXs deployed** (exports not NIDs) -> 1150 unresolved imports -> `sceKernelMapDirectMemory` returned NULL -> write to `[0+0x20]` | [x] Fixed by deploying `build-full/core/libs/libs/*.prx` |
| 10 | `nid_db.xml` populated (51,107 entries) & `oARLr0ca9N8` stubbed | [x] Done |
| 11 | `CrashReport.cpp` on-demand `GuestArenaCommit` & scratch redirect loop guard | [x] Done |
| 12 | `app.exe` binary patches #1–#4 (animation, movsxd, vector empty check, GnmTexture pool fallback) | [x] Applied (`.bak` preserved) |
| 13 | `STATUS_STACK_OVERFLOW` (`0xc00000fd`) on `0x400000..0x610000` stack during direct execution | [ ] Open (current blocker) |
| 14 | Hot vertex attribute fault at `0x14022f0df` (`[rdx+rsi]`) | [ ] Open |
| 15 | `libSceGnm.prx` full rebuild `_ZN14VideoOutDriver10SubmitFlipEiiix` export conflict | [ ] Open |
| 16 | Local `VirtualAlloc` fallback in `sceKernelMapDirectMemory(2)` & scratch redirect | [ ] Review / remove once real paths work |

## Next Steps (priority order)

1. [ ] **Fix `STATUS_STACK_OVERFLOW` (`0xc00000fd`)**: identify what recurses or exhausts the `0x400000..0x610000` stack during direct execution.
2. [ ] **Fix `0x14022f0df` vertex buffer pointer fault**: add a guard for null/unmapped `rdx` at `0x14022f0d3` (code cave `0x1403a8cda`), or map the underlying GPU descriptor memory.
3. [ ] **Verify visible window & Vulkan presentation** once direct execution runs without crashing.
4. [ ] **Resolve `libSceGnm.prx` / `libSceVideoOut.prx` symbol ownership** for `VideoOutDriver::SubmitFlip` and clean up verbose `ReportCrash` logging in `CrashReport.cpp`.
5. [ ] **Remove workarounds**: libkernel `VirtualAlloc` fallbacks, scratch redirect, and binary caves once real paths work.
6. [ ] **Fix `tools-fetch/reloc_diagnostic.py`** to parse program headers and `DT_RELA`/`DT_JMPREL` when section headers are absent.
7. [ ] Then: asset loading, file I/O, full gameplay stability.

## Debugging Cheat Sheet

- PE image base `0x140000000`; ELF vaddr 0 is RVA `0x10000`: `ELF vaddr = RVA - 0x10000`; for `objdump -b binary`, file offset = vaddr + `0x4000`.
- Import stubs are `ff 25 <rel32>; 68 <idx>; e9 ...`; `<idx>` indexes `DT_SCE_JMPREL` (Orbis dynamic tags: strtab `0x18`, symtab `0x2868`, jmprel `0x5be0`, relative to the SCE dynlib segment at file offset `0x515be0`).
- NID = base64url-ish(SHA-1(name + `518D64A635DED8C1E6B039B1C3E55230`)[:8] reversed), `/` replaced by `-`.
- `trace_app.py` attaches a debugger and prints first/second-chance exceptions, debug strings and exit code; `APS5_TRACE_CALLS=all` with a `--trace-imports` build lists unresolved imports.
- `LoadLibrary` error 127 on a PRX usually means a missing dependency DLL or a missing export in a dependency (`libc.prx` is the root of the chain).

## Files

### Core C++
- `AnyPS4/core/relinker/elfpatcher/src/windows/WindowsEntryStubBuilder.cpp` - entry stub, VEH, import resolution
- `AnyPS4/core/relinker/elfpatcher/src/windows/WindowsPePatcher.cpp` - PE writer
- `AnyPS4/core/libs/CMakeLists.txt` - `libs` target (build then NID-patch every PRX)
- `AnyPS4/core/libs/prx/libc/preserve_exports.txt` - exports kept un-hashed
- `AnyPS4/core/libs/prx/libkernel/DirectMemory/Export.cpp` - direct memory (contains the local fallback)
- `AnyPS4/core/libs/prx/libc/src/specifics/windows/CrashReport.cpp` - crash reports, on-demand GuestArena commit, SSE4A emulation
- `AnyPS4/core/libs/prx/libSceGnm/src/GnmImpl.cpp` - GNM implementation (SubmitFlip wiring)

### Python tools (`tools-fetch/`)
- `main_app.py` GUI pipeline; `prx_inventory.py`, `prx_gap_analysis.py`; `trace_app.py`; `reloc_diagnostic.py` (needs the fix above); `nid_lookup.py`, `nid_db.py`.

## Build and Test

```powershell
# relinker
cd C:\PersonalProjects\AnyPs4\AnyPS4\build-full
$env:PATH='C:\PersonalProjects\AnyPs4\mingw15\mingw64\bin;'+$env:PATH
cmake --build . --target relinker

# PRXs (NID-patched), ~4 minutes, then deploy
cmake --build . --target libs -j 8
robocopy core\libs\libs C:\PS4\export_Limbo.PS4-PRELUDE\libs *.prx

# relink and run
cd core\relinker
.\relinker.exe --ps4 --lazy-binding --skip-sce-module --windows 'C:\PS4\export_Limbo.elf' 'C:\PS4\export_Limbo.PS4-PRELUDE\app.exe'
cd C:\PS4\export_Limbo.PS4-PRELUDE; .\app.exe

# trace
cd C:\PersonalProjects\AnyPs4\tools-fetch
python trace_app.py 'C:\PS4\export_Limbo.PS4-PRELUDE\app.exe' 'C:\PS4\export_Limbo.PS4-PRELUDE'
```

If `app.exe` is still running, relinking fails with "Cannot open output file"; stop the process first.
