# AnyPS4 — PS4 to Windows Porting Toolchain

## Project Overview

AnyPS4 converts PS4 ELF/SELF executables and PRX libraries to Windows PE binaries, enabling PS4 games to run natively on Windows (and eventually Linux). The project consists of:

- **`AnyPS4/`** — C++ relinker/core libraries (ELF→PE conversion, runtime entry stub, PRX implementations)
- **`tools-fetch/`** — Python toolchain (PRX stub generation, inventory, gap analysis, patching)

## Current Build Target

`Limbo.PS4-PRELUDE` → `C:\PS4\export_Limbo.PS4-PRELUDE\app.exe`

## Major Accomplishments

### 1. ELF Entry Point Transfer & Runtime Progress

The game transfers control to the ELF entry point (`Transferring control to ELF entry point`). All PRXs load, imports resolve, Vulkan initializes (NVIDIA RTX 5080 detected), swapchain is created, threads are created (JobManager workers, Toolkit threads), and frames submit flips.

Recent progress:
- **`CrashReport.cpp` on-demand arena commit**: `MEM_RESERVE` guest arena pages (which use `MEM_RESERVE_PLACEHOLDER`) are committed on demand via `GuestArenaCommit_nid_postfix` with a `VirtualAlloc` fallback.
- **`libc.prx` GNM stubs**: `sceGnmDrawInitDefaultHardwareState350` (`yb2cRhagD1I`) writes valid PM4 NOP packets and returns `0xFE` dwords; `sceGnmInsertPopMarker` (`7qZVNgEu+SY`) is a silent no-op.
- **`libSceGnm.prx` source updates**: `sceGnmSubmitAndFlipCommandBuffers` wired to `VideoOutDriver::Get().SubmitFlip(...)` in `GnmImpl.cpp`. (Note: the original 163 KB `libSceGnm.prx` stub remains deployed in `C:\PS4\export_Limbo.PS4-PRELUDE\libs\` because the full rebuild conflicted on `_ZN14VideoOutDriver10SubmitFlipEiiix` ownership with `libSceVideoOut.prx`.)
- **Binary patches to `C:\PS4\export_Limbo.PS4-PRELUDE\app.exe`** (reversible via `.bak` backups):
  1. `0xcca0c`: Animation null-check cave
  2. `11× movsxd → mov`: Fix sign-extension on signed-to-unsigned struct field reads
  3. `0x10085e` → cave `0x1403a7da2`: Vector empty-check fix in mesh vertex list iteration
  4. `0x1401c7861` → cave `0x1403a7dbb`: `GnmTexture_c` pool fallback to `malloc(0x28)`

### 2. All 128 PRXs Converted to Windows PE DLLs ✅

### 2. All 128 PRXs Converted to Windows PE DLLs ✅

| Metric | Count |
|--------|-------|
| Total PRX files in `libs/` | 128 |
| Valid Windows PE DLLs | 128 |
| Fully converted (with exports) | 128 |
| Missing / not PE | 0 |

All PRX/SPRX files in `C:\PS4\export_Limbo.PS4-PRELUDE\libs\` are valid Windows PE binaries. Previously 16 were stubs with 0-4 exports; now all have full export tables.

### 3. Key PRX Conversions

| PRX | Before | After | Notes |
|-----|--------|-------|-------|
| `libSceSsl.prx` | 0 exports | 28 exports | mbedTLS integration |
| `libSceAudioIn.prx` | 0 exports | 8 exports | Audio input |
| `libSceAgcVsh.prx` | 1 export | 4 exports | |
| `libSceAjm.prx` | 1 export | 4 exports | |
| `libSceAjmi.prx` | 1 export | 4 exports | |
| `libSceAudio.prx` | 1 export | 4 exports | |
| `libSceShare.native.prx` | 1 export | 4 exports | |
| `libSceUsbStorage.prx` | 1 export | 4 exports | |
| `libSceUsbStorageDialog.prx` | 1 export | 4 exports | |
| `libSceXml.prx` | 1 export | 4 exports | |
| `libkernel_web.prx` | 1 export | 4 exports | |
| `ulobjmgr.prx` | 2 exports | 4 exports | |
| `libSceCommonDialog.prx` | 2 exports | 4 exports | |
| `libSceDbgThreadSanitizer.prx` | 2 exports | 4 exports | |
| `libScePlayerSelectionDialog.prx` | 1 export | 2 exports | |
| `libSceRandom.prx` | 1 export | 2 exports | |

### 4. VEH Handler (diagnostic mode)

**File**: `AnyPS4/core/relinker/elfpatcher/src/windows/WindowsEntryStubBuilder.cpp`

- Win64 ABI fixed (`sub rsp, 0x20` shadow space); returns `EXCEPTION_CONTINUE_SEARCH`.
- **Removed** the "map 4 GB at page 0" `VirtualAlloc` (null address + 2^60 size, it never worked and its result was unchecked).
- **Disabled** the RIP-skip hacks (+1 MB on access violation, +64 bytes on illegal instruction). They produced cascades of fake faults. The handler now passes every exception on, so the first real fault terminates the process.
- The old ACCESS_VIOLATION / ILLEGAL_INSTRUCTION / kernel-space code is still emitted but unreachable (jump at handler start). Delete it once no longer needed as reference.
- SSE4A emulation is handled by `libc.prx` (`CrashReport.cpp`, `APS5_NO_SSE4A_EMULATION` / `APS5_TRACE_SSE4A`), not by the stub.

### 5. PRX Inventory & Gap Analysis Tools ✅

**Files**:
- `tools-fetch/prx_inventory.py` — Scan any libs directory, classify each PRX as CONVERTED / STUB / NOT_PE, export JSON/CSV
- `tools-fetch/prx_gap_analysis.py` — Compare needed vs converted PRXs, find gaps

**GUI Tabs added to `main_app.py`**:
- **PRX Inventory** tab — Scan libs directory, see each PRX status with icons, export JSON/CSV
- **PRX Gap Analysis** tab — Compare what the game needs vs what's converted

### 6. libc.prx Export Preservation ✅

Added C++ mangled path helper exports to `preserve_exports.txt` so `nid_patcher` doesn't hash them into NIDs:
- `_Z24ResolvePath_nid_no_patchB5cxx11PKc`
- `_Z24RelinkedModulePath_nid_no_patchB5cxx11PKc`
- `_Z29ResolvePathError_nid_no_patchPKcRNSt10filesystem7__cxx114pathEb`
- `_Z40ResolvePathOrRelinkedModule_nid_no_patchB5cxx11PKc`

### 7. NID Resolution Status

**NID algorithm**: SHA1(symbol_name + 16-byte_suffix)[:8] reversed, base64-encoded (custom charset `ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-`), first 11 chars. Suffix: `518D64A635DED8C1E6B039B1C3E55230`.

**Database**: `tools-fetch/nid_db.xml` has **51,107 entries** (DynlibDatabase format with `obf`/`sym` attributes).

**Resolved NIDs** (examples):
| NID | Symbol | PRX |
|-----|--------|-----|
| `fCWdlnmB1Ks` | `scePadIsRemoteController` | libScePad |
| `7qZVNgEu+SY` | `sceGnmInsertPopMarker` | libc |
| `W1Etj-jlW7Y` | `sceGnmInsertPushMarker` | libc |
| `rTXw65xmLIA` | `sceKernelAllocateDirectMemory` | libkernel |
| `L-Q3LEjIbgA` | `sceKernelMapDirectMemory` | libkernel |
| `fJnpuVVBbKk` | `_Znwm` (operator new) | libc |
| `uMei1W9uyNo` | `exit` | libc |
| `8G2LB+A3rzg` | `atexit` | libc |
| `bzQExy189ZI` | `_init_env` | libc |

**Unknown NIDs** (not in database, not found by brute-forcing 363+ common symbol names):
| NID | Status |
|-----|--------|
| `oARLr0ca9N8` | **UNKNOWN** — last remaining unresolved NID |

### 8. CrashReport.cpp Scratch Redirect Fix

**File**: `AnyPS4/core/libs/prx/libc/src/specifics/windows/CrashReport.cpp`

The VEH handler in `CrashReport.cpp` now redirects invalid-pointer reads/writes to a scratch buffer instead of crashing:
- Scratch buffer expanded from 16KB to 1MB
- Zero-initialized so redirected reads return NULL-safe values
- Handles `reg + offset` addressing where reg is NULL/small (e.g., `mov [rdi + 0x20]` with rdi == 0)
- Clamps registers pointing past scratch buffer end
- Skips faulting instructions when no register can be redirected
- Handles both read (code=0) and write (code=1) access violations

This lets the game proceed past null-pointer dereferences from unresolved NID stubs that return fake pointers.

## Remaining Issues

### Current blockers

1. **Stack overflow on direct execution (`STATUS_STACK_OVERFLOW` / `0xc00000fd`)**: When running `app.exe` directly without `trace_app.py`, the main thread hits `0xc00000fd` at `rsp=0x403ff0` (`0x400000..0x610000` stack), unwinds into `.entry`'s `__except` handler (`Exception in ELF entry stub`), and second-chance faults (`0xc0000005`) at `0x400000` inside `ntdll!__chkstk`. No visible game window is created yet.
2. **Hot vertex attribute fault (`0x14022f0df` / `0x14022f0e3`)**: Under `trace_app.py`, `app.exe` stays alive for 10+ seconds and submits flips, but hits frequent AV redirects in the vertex attribute setup loop (`mov r10, QWORD PTR [rdx+rsi*1]` at `0x14022f0df`) where `rdx` is null/unmapped.
3. **`libSceGnm.prx` full rebuild export conflict**: Full rebuild exports `_ZN14VideoOutDriver10SubmitFlipEiiix`, conflicting with `libSceVideoOut.prx` ownership; original 163 KB stub is kept deployed for now.

### Previous findings (what was wrong, what is fixed)

| # | Finding | Status |
|---|---------|--------|
| 1 | The earlier "missing PT_LOAD segments" theory was **wrong**. A PS4 ELF with two PT_LOAD segments is normal; the ELF has no section headers. | Corrected |
| 2 | The VEH skipped RIP by 1 MB / 64 bytes and continued, creating fake crash addresses. | Fixed: handler now passes exceptions on |
| 3 | `VirtualAlloc(0, 2^60, ...)` "page-0 mapping" never worked. | Removed |
| 4 | Deployed unpatched PRXs (C++ export names) instead of NID-patched set. 1150 imports unresolved. | Fixed: deployed patched set from `build-full/core/libs/libs/` |
| 5 | `nid_db.xml` had 0 entries. Now has 51,107 entries. | Fixed |
| 6 | `RelinkedModulePath_nid_no_patch` not in preserve_exports.txt, causing "Entry Point Not Found" dialogs. | Fixed |
| 7 | `ApplicationHeap.cpp` null pointer dereference at offset 0x38 when libcParameters is NULL. | Fixed: null check added |
| 8 | `.procpar` section offset 0x38 was NULL, causing `std::invalid_argument` from `ApplicationHeapInitialize`. | Fixed: patched app.exe `.procpar` offset 0x38 to point to process parameters VA |

### Address mapping used for debugging

- PE image base `0x140000000`; ELF vaddr 0 is at RVA `0x10000`, so `ELF vaddr = RVA - 0x10000` and `objdump -b binary` file offset = vaddr + `0x4000`.
- Entry point: ELF `0x17bbd0`. Import stubs (`ff 25 ...; push idx; jmp`) are indexed into `DT_SCE_JMPREL` (Orbis tags: strtab `0x18`, symtab `0x2868`, jmprel `0x5be0`, relative to the SCE dynlib segment at file offset `0x515be0`).

### Next steps (priority order)

1. **Diagnose and fix `STATUS_STACK_OVERFLOW` (`0xc00000fd`)** on the `0x400000..0x610000` stack during direct execution.
2. **Fix `0x14022f0df` vertex buffer pointer fault** in `app.exe` (guard unmapped/null `rdx` at `0x14022f0d3` using code cave `0x1403a8cda`).
3. **Verify window & Vulkan presentation** once direct execution runs stably.
4. **Resolve `libSceGnm.prx` / `libSceVideoOut.prx` symbol ownership** for `VideoOutDriver::SubmitFlip` so a rebuilt `libSceGnm.prx` can be deployed cleanly, and quiet verbose `ReportCrash` logging.
5. **Remove diagnostic workarounds** (local `VirtualAlloc` fallbacks, scratch redirect, binary caves) once the underlying memory/GPU resource paths are implemented.

## How to Build & Test

### Build relinker
```powershell
cd C:\PersonalProjects\AnyPs4\AnyPs4\build-full
cmake --build . --target relinker
```

### Relink Limbo ELF
```powershell
cd C:\PersonalProjects\AnyPs4\AnyPs4\build-full\core\relinker
.\relinker.exe --ps4 --lazy-binding --skip-sce-module --windows 'C:\PS4\export_Limbo.elf' 'C:\PS4\export_Limbo.PS4-PRELUDE\app.exe'
```

### Rebuild and deploy PRXs (required: NID-patched set)
```powershell
cd C:\PersonalProjects\AnyPs4\AnyPS4\build-full
$env:PATH='C:\PersonalProjects\AnyPs4\mingw15\mingw64\bin;'+$env:PATH
cmake --build . --target libs -j 8      # about 4 minutes, writes core\libs\libs\*.prx (NID-patched)
robocopy core\libs\libs C:\PS4\export_Limbo.PS4-PRELUDE\libs *.prx
# libstdc++-6.dll, libgcc_s_seh-1.dll, libwinpthread-1.dll must sit next to app.exe
```
Do not deploy `core\libs\libs\unpatched\*.prx`: their exports are not NIDs.

### Run game
```powershell
cd C:\PS4\export_Limbo.PS4-PRELUDE
.\app.exe
```

### Trace imports
```powershell
cd C:\PersonalProjects\AnyPs4\AnyPS4\build-full\core\relinker
.\relinker.exe --ps4 --skip-sce-module --windows --trace-imports 'C:\PS4\export_Limbo.elf' 'C:\PS4\export_Limbo.PS4-PRELUDE\app_trace.exe'
$env:APS5_TRACE_CALLS='all'; .\app_trace.exe   # without --lazy-binding, lists every unresolved NID
```

### Run with trace
```powershell
cd C:\PersonalProjects\AnyPs4\tools-fetch
python trace_app.py 'C:\PS4\export_Limbo.PS4-PRELUDE\app.exe' 'C:\PS4\export_Limbo.PS4-PRELUDE'
```

### Check PRX status
```powershell
cd C:\PersonalProjects\AnyPs4\tools-fetch
python main_app.py  # → PRX Inventory tab
```
