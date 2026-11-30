import ctypes
from ctypes import wintypes
import sys
import os
import builtins
import functools
builtins.print = functools.partial(builtins.print, flush=True)

DEBUG_ONLY_THIS_PROCESS = 0x00000002
INFINITE = 0xFFFFFFFF
DBG_CONTINUE = 0x00010002
DBG_EXCEPTION_NOT_HANDLED = 0x80010001
THREAD_ALL_ACCESS = 0x001F03FF

class EXCEPTION_RECORD(ctypes.Structure):
    pass
EXCEPTION_RECORD._fields_ = [
    ('ExceptionCode', wintypes.DWORD),
    ('ExceptionFlags', wintypes.DWORD),
    ('ExceptionRecord', ctypes.POINTER(EXCEPTION_RECORD)),
    ('ExceptionAddress', ctypes.c_void_p),
    ('NumberParameters', wintypes.DWORD),
    ('ExceptionInformation', ctypes.c_size_t * 15),
]

class EXCEPTION_DEBUG_INFO(ctypes.Structure):
    _fields_ = [
        ('ExceptionRecord', EXCEPTION_RECORD),
        ('dwFirstChance', wintypes.DWORD),
    ]

class OUTPUT_DEBUG_STRING_INFO(ctypes.Structure):
    _fields_ = [
        ('lpDebugStringData', ctypes.c_void_p),
        ('fUnicode', wintypes.WORD),
        ('nDebugStringLength', wintypes.WORD),
    ]

class UNION_DEBUG_INFO(ctypes.Union):
    _fields_ = [
        ('Exception', EXCEPTION_DEBUG_INFO),
        ('DebugString', OUTPUT_DEBUG_STRING_INFO),
        ('ExitProcess', wintypes.DWORD),
        ('pad', ctypes.c_uint8 * 160),
    ]

class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [
        ('dwDebugEventCode', wintypes.DWORD),
        ('dwProcessId', wintypes.DWORD),
        ('dwThreadId', wintypes.DWORD),
        ('u', UNION_DEBUG_INFO),
    ]

# CONTEXT structure for x64 — CONTEXT_ALL = 0x10007f
class CONTEXT64(ctypes.Structure):
    _fields_ = [
        ('P1Home',   ctypes.c_uint64),
        ('P2Home',   ctypes.c_uint64),
        ('P3Home',   ctypes.c_uint64),
        ('P4Home',   ctypes.c_uint64),
        ('P5Home',   ctypes.c_uint64),
        ('P6Home',   ctypes.c_uint64),
        ('ContextFlags', wintypes.DWORD),
        ('MxCsr',    wintypes.DWORD),
        ('SegCs',    wintypes.WORD),
        ('SegDs',    wintypes.WORD),
        ('SegEs',    wintypes.WORD),
        ('SegFs',    wintypes.WORD),
        ('SegGs',    wintypes.WORD),
        ('SegSs',    wintypes.WORD),
        ('EFlags',   wintypes.DWORD),
        ('Dr0',      ctypes.c_uint64),
        ('Dr1',      ctypes.c_uint64),
        ('Dr2',      ctypes.c_uint64),
        ('Dr3',      ctypes.c_uint64),
        ('Dr6',      ctypes.c_uint64),
        ('Dr7',      ctypes.c_uint64),
        ('Rax',      ctypes.c_uint64),
        ('Rcx',      ctypes.c_uint64),
        ('Rdx',      ctypes.c_uint64),
        ('Rbx',      ctypes.c_uint64),
        ('Rsp',      ctypes.c_uint64),
        ('Rbp',      ctypes.c_uint64),
        ('Rsi',      ctypes.c_uint64),
        ('Rdi',      ctypes.c_uint64),
        ('R8',       ctypes.c_uint64),
        ('R9',       ctypes.c_uint64),
        ('R10',      ctypes.c_uint64),
        ('R11',      ctypes.c_uint64),
        ('R12',      ctypes.c_uint64),
        ('R13',      ctypes.c_uint64),
        ('R14',      ctypes.c_uint64),
        ('R15',      ctypes.c_uint64),
        ('Rip',      ctypes.c_uint64),
        # XMM + floating point state follow but we don't need them
        ('FltSave',  ctypes.c_uint8 * 512),
    ]

kernel32 = ctypes.WinDLL('kernel32', use_last_error=True)
kernel32.ReadProcessMemory.argtypes  = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
kernel32.ReadProcessMemory.restype   = wintypes.BOOL
kernel32.WriteProcessMemory.argtypes = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
kernel32.WriteProcessMemory.restype  = wintypes.BOOL
kernel32.WaitForDebugEvent.argtypes  = [ctypes.c_void_p, wintypes.DWORD]
kernel32.WaitForDebugEvent.restype   = wintypes.BOOL
kernel32.ContinueDebugEvent.argtypes = [wintypes.DWORD, wintypes.DWORD, wintypes.DWORD]
kernel32.ContinueDebugEvent.restype  = wintypes.BOOL
kernel32.OpenThread.argtypes         = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
kernel32.OpenThread.restype          = wintypes.HANDLE
kernel32.GetThreadContext.argtypes   = [wintypes.HANDLE, ctypes.c_void_p]
kernel32.GetThreadContext.restype    = wintypes.BOOL
kernel32.SetThreadContext.argtypes   = [wintypes.HANDLE, ctypes.c_void_p]
kernel32.SetThreadContext.restype    = wintypes.BOOL

psapi = ctypes.WinDLL('psapi', use_last_error=True)
psapi.EnumProcessModules.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.HMODULE), wintypes.DWORD, ctypes.POINTER(wintypes.DWORD)]
psapi.EnumProcessModules.restype  = wintypes.BOOL
psapi.GetModuleFileNameExW.argtypes = [wintypes.HANDLE, wintypes.HMODULE, wintypes.LPWSTR, wintypes.DWORD]
psapi.GetModuleFileNameExW.restype  = wintypes.DWORD

EXCEPTION_DEBUG_EVENT    = 1
CREATE_THREAD_DEBUG_EVENT = 2
CREATE_PROCESS_DEBUG_EVENT = 3
EXIT_THREAD_DEBUG_EVENT  = 4
EXIT_PROCESS_DEBUG_EVENT = 5
LOAD_DLL_DEBUG_EVENT     = 6
UNLOAD_DLL_DEBUG_EVENT   = 7
OUTPUT_DEBUG_STRING_EVENT = 8
RIP_EVENT                = 9

# INT3 breakpoint VAs in app.exe
# 0x14039bb00 = sceKernelWaitSema   jmp-stub  (NID Zxa0VhQVTsk)
# 0x14039bb10 = sceKernelSignalSema jmp-stub  (NID 4czppHBiriw)
# 0x14039bae0 = sceKernelCreateSema jmp-stub  (NID 188x57JYp0g)
WAIT_SEMA_VA   = 0x14039bb00
SIGNAL_SEMA_VA = 0x14039bb10
CREATE_SEMA_VA = 0x14039bae0
INIT_HW_BEFORE = 0x140236b54
INIT_HW_AFTER  = 0x140236b59
WAIT_SAFE_CALL = 0x1401cc01d

BP_NAMES = {
    WAIT_SEMA_VA:   'WaitSema  ',
    SIGNAL_SEMA_VA: 'SignalSema',
    CREATE_SEMA_VA: 'CreateSema',
    INIT_HW_BEFORE: 'InitHwBefore',
    INIT_HW_AFTER:  'InitHwAfter',
    WAIT_SAFE_CALL: 'WaitSafeCall',
}

class STARTUPINFO(ctypes.Structure):
    _fields_ = [
        ('cb',              wintypes.DWORD),
        ('lpReserved',      wintypes.LPWSTR),
        ('lpDesktop',       wintypes.LPWSTR),
        ('lpTitle',         wintypes.LPWSTR),
        ('dwX',             wintypes.DWORD),
        ('dwY',             wintypes.DWORD),
        ('dwXSize',         wintypes.DWORD),
        ('dwYSize',         wintypes.DWORD),
        ('dwXCountChars',   wintypes.DWORD),
        ('dwYCountChars',   wintypes.DWORD),
        ('dwFillAttribute', wintypes.DWORD),
        ('dwFlags',         wintypes.DWORD),
        ('wShowWindow',     wintypes.WORD),
        ('cbReserved2',     wintypes.WORD),
        ('lpReserved2',     ctypes.c_char_p),
        ('hStdInput',       wintypes.HANDLE),
        ('hStdOutput',      wintypes.HANDLE),
        ('hStdError',       wintypes.HANDLE),
    ]

class MEMORY_BASIC_INFORMATION(ctypes.Structure):
    _fields_ = [
        ('BaseAddress',       ctypes.c_void_p),
        ('AllocationBase',   ctypes.c_void_p),
        ('AllocationProtect',wintypes.DWORD),
        ('PartitionId',      wintypes.WORD),
        ('RegionSize',       ctypes.c_size_t),
        ('State',            wintypes.DWORD),
        ('Protect',          wintypes.DWORD),
        ('Type',             wintypes.DWORD),
    ]

class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [
        ('hProcess',  wintypes.HANDLE),
        ('hThread',   wintypes.HANDLE),
        ('dwProcessId', wintypes.DWORD),
        ('dwThreadId',  wintypes.DWORD),
    ]


def install_bp(hProcess, va, saved_bytes):
    """Write INT3 at va; save original byte in saved_bytes dict."""
    orig = ctypes.c_uint8()
    br   = ctypes.c_size_t()
    kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(va), ctypes.byref(orig), 1, ctypes.byref(br))
    saved_bytes[va] = orig.value
    int3 = ctypes.c_uint8(0xCC)
    kernel32.WriteProcessMemory(hProcess, ctypes.c_void_p(va), ctypes.byref(int3), 1, ctypes.byref(br))


def restore_bp(hProcess, va, saved_bytes):
    """Restore the original byte at va."""
    orig = ctypes.c_uint8(saved_bytes[va])
    br   = ctypes.c_size_t()
    kernel32.WriteProcessMemory(hProcess, ctypes.c_void_p(va), ctypes.byref(orig), 1, ctypes.byref(br))


def get_ctx(hThread):
    ctx = CONTEXT64()
    ctx.ContextFlags = 0x10007F  # CONTEXT_ALL
    kernel32.GetThreadContext(hThread, ctypes.byref(ctx))
    return ctx


def set_ctx(hThread, ctx):
    kernel32.SetThreadContext(hThread, ctypes.byref(ctx))


def read_u64(hProcess, va):
    val = ctypes.c_uint64()
    br  = ctypes.c_size_t()
    kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(va), ctypes.byref(val), 8, ctypes.byref(br))
    return val.value


def read_stack_caller(hProcess, rsp):
    """Return the return address sitting on the stack (8 bytes at [rsp])."""
    return read_u64(hProcess, rsp)


# After flip #2 we stop logging CreateSema to reduce noise — only Sema counts
flip_count = [0]  # mutable for closure


def trace(exe_path, cwd):
    si = STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()

    cmd = f'"{exe_path}"'
    ok = kernel32.CreateProcessW(
        exe_path, cmd,
        None, None, False,
        DEBUG_ONLY_THIS_PROCESS,
        None, cwd,
        ctypes.byref(si),
        ctypes.byref(pi)
    )
    if not ok:
        print(f"CreateProcess failed: {ctypes.get_last_error()}")
        return

    print(f"Process started PID={pi.dwProcessId}")
    hProcess = pi.hProcess

    # Breakpoint bookkeeping
    saved_bytes   = {}   # va -> original byte
    single_step   = {}   # tid -> va_to_reinstall  (after single-step, reinstall BP at that va)
    bp_vas        = set(BP_NAMES.keys())
    bps_installed = False   # install after CREATE_PROCESS_DEBUG_EVENT

    # sema call counters (for concise summary)
    wait_count   = 0
    signal_count = 0
    sema_names   = {}   # sema_va -> creation call# for labelling

    exc_count = {}

    event = DEBUG_EVENT()
    while True:
        if not kernel32.WaitForDebugEvent(ctypes.byref(event), INFINITE):
            break

        code        = event.dwDebugEventCode
        cont_status = DBG_CONTINUE

        # ------------------------------------------------------------------ #
        # Install breakpoints once we have a valid hProcess from the loader   #
        # ------------------------------------------------------------------ #
        if code == CREATE_PROCESS_DEBUG_EVENT and not bps_installed:
            for va in bp_vas:
                install_bp(hProcess, va, saved_bytes)
            bps_installed = True
            print(f"[BP] Installed breakpoints at: {[hex(v) for v in bp_vas]}")

        # ------------------------------------------------------------------ #
        # Debug string passthrough                                            #
        # ------------------------------------------------------------------ #
        elif code == OUTPUT_DEBUG_STRING_EVENT:
            dbg    = event.u.DebugString
            length = dbg.nDebugStringLength
            addr   = dbg.lpDebugStringData
            buf    = ctypes.create_string_buffer(length)
            br     = ctypes.c_size_t()
            kernel32.ReadProcessMemory(hProcess, addr, buf, length, ctypes.byref(br))
            try:
                msg = buf.raw[:br.value].decode('utf-8', errors='replace').rstrip('\r\n')
                print(f"[DebugString] {msg}")
                # Count flips so we can flag "AFTER flip #2"
                if 'buf_idx=2' in msg and 'flip #2' in msg:
                    flip_count[0] = 3   # 3 means we've seen flip #2
                elif 'buf_idx=' in msg and 'flip #' in msg:
                    flip_count[0] = max(flip_count[0], 1)
            except Exception:
                print(f"[DebugString raw] {buf.raw[:br.value]}")

        # ------------------------------------------------------------------ #
        # Exception events — handle INT3 BPs and pass through others         #
        # ------------------------------------------------------------------ #
        elif code == EXCEPTION_DEBUG_EVENT:
            exc  = event.u.Exception
            rec  = exc.ExceptionRecord
            ec   = rec.ExceptionCode
            ea   = rec.ExceptionAddress or 0
            tid  = event.dwThreadId
            first = exc.dwFirstChance

            # ---- INT3 from one of our breakpoints ---- #
            if ec == 0x80000003 and ea in bp_vas and bps_installed:
                hTh = kernel32.OpenThread(THREAD_ALL_ACCESS, False, tid)
                ctx = get_ctx(hTh)

                # RIP points past the INT3 (at INT3+1); back up by 1
                ctx.Rip -= 1
                bp_va = ctx.Rip  # the actual stub VA

                name = BP_NAMES.get(bp_va, f'bp_{bp_va:#x}')
                after_flip2 = (flip_count[0] >= 3)
                tag = " [AFTER FLIP#2]" if after_flip2 else ""

                # args: RDI=sema_handle, RSI=count, RDX=timeout
                sema_h  = ctx.Rdi
                count_v = ctx.Rsi
                timeout = ctx.Rdx
                caller  = read_stack_caller(hProcess, ctx.Rsp)

                if bp_va == CREATE_SEMA_VA:
                    sema_names[sema_h] = f"sema#{len(sema_names)}"
                    if not after_flip2 or True:  # always log CreateSema
                        print(f"[SEMA] {name}{tag} TID={tid:#010x}  sema_ptr={sema_h:#018x}  caller={caller:#018x}")

                elif bp_va == WAIT_SEMA_VA:
                    wait_count += 1
                    to_str = "INF" if timeout == 0xFFFFFFFFFFFFFFFF or timeout == 0xFFFFFFFF else f"{timeout}ms"
                    print(f"[SEMA] {name}{tag} #{wait_count:<5} TID={tid:#010x}  sema={sema_h:#018x}  count={count_v}  timeout={to_str}  caller={caller:#018x}")

                elif bp_va == SIGNAL_SEMA_VA:
                    signal_count += 1
                    print(f"[SEMA] {name}{tag} #{signal_count:<5} TID={tid:#010x}  sema={sema_h:#018x}  count={count_v}  caller={caller:#018x}")

                elif bp_va in (INIT_HW_BEFORE, INIT_HW_AFTER, WAIT_SAFE_CALL):
                    ptr = ctx.R14 if bp_va == WAIT_SAFE_CALL else ctx.Rbx
                    vals = [0, 0, 0]
                    for idx in range(3):
                        buf = ctypes.c_uint64()
                        br = ctypes.c_size_t()
                        if kernel32.ReadProcessMemory(hProcess, ptr + idx * 8, ctypes.byref(buf), 8, ctypes.byref(br)):
                            vals[idx] = buf.value
                    print(f"[GNM_BP] {name} ptr={ptr:#018x} begin={vals[0]:#018x} end={vals[1]:#018x} cmd={vals[2]:#018x} rax={ctx.Rax:#018x} rdi={ctx.Rdi:#018x} rsi={ctx.Rsi:#018x}")

                # Restore original byte, enable single-step to reinstall
                restore_bp(hProcess, bp_va, saved_bytes)
                ctx.EFlags |= 0x100   # TF — single-step flag
                single_step[tid] = bp_va
                set_ctx(hTh, ctx)
                kernel32.CloseHandle(hTh)
                cont_status = DBG_CONTINUE

            # ---- Single-step: reinstall the BP we just stepped past ---- #
            elif ec == 0x80000004 and tid in single_step:
                bp_va = single_step.pop(tid)
                install_bp(hProcess, bp_va, saved_bytes)
                # Clear TF just in case (GetThreadContext + SetThreadContext)
                hTh = kernel32.OpenThread(THREAD_ALL_ACCESS, False, tid)
                ctx = get_ctx(hTh)
                ctx.EFlags &= ~0x100
                set_ctx(hTh, ctx)
                kernel32.CloseHandle(hTh)
                cont_status = DBG_CONTINUE

            # ---- All other exceptions — pass through to VEH handler ---- #
            else:
                key   = (ec, ea)
                cnt   = exc_count.get(key, 0) + 1
                exc_count[key] = cnt
                first_str = "first-chance" if first else "SECOND-CHANCE (UNHANDLED)"

                # Capture thread context (registers) for diagnostics
                hTh = kernel32.OpenThread(THREAD_ALL_ACCESS, False, tid)
                ctx = get_ctx(hTh)

                # Read faulting instruction bytes
                instr_bytes = b""
                if ec == 0xC0000005 and rec.NumberParameters >= 2:
                    fault_addr = rec.ExceptionInformation[1]
                    try:
                        buf = ctypes.create_string_buffer(16)
                        br = ctypes.c_size_t()
                        if kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(ea), buf, 16, ctypes.byref(br)):
                            instr_bytes = buf.raw[:br.value]
                    except Exception:
                        pass

                # Identify containing module
                mod_name = "?"
                try:
                    hMod = wintypes.HMODULE()
                    cbNeeded = wintypes.DWORD()
                    if psapi.EnumProcessModules(hProcess, ctypes.byref(hMod), ctypes.sizeof(hMod), ctypes.byref(cbNeeded)):
                        path_buf = ctypes.create_unicode_buffer(260)
                        if psapi.GetModuleFileNameExW(hProcess, hMod, path_buf, 260):
                            mod_name = os.path.basename(path_buf.value)
                except Exception:
                    pass

                # Capture stack addresses
                stack_addrs = []
                try:
                    rsp = ctx.Rsp
                    for off in range(0, 64, 8):
                        val = read_u64(hProcess, rsp + off)
                        if val != 0:
                            stack_addrs.append((off, val))
                except Exception:
                    pass

                instr_hex = " ".join(f"{b:02x}" for b in instr_bytes) if instr_bytes else "(unreadable)"

                # Log all exceptions (no suppression)
                print(f"[Exception #{cnt}] code=0x{ec:08x} at 0x{ea:016x} ({first_str}) "
                      f"tid={tid:#x} module={mod_name}")
                print(f"  instr bytes: {instr_hex}")
                print(f"  rax={ctx.Rax:#018x} rbx={ctx.Rbx:#018x} rcx={ctx.Rcx:#018x} rdx={ctx.Rdx:#018x}")
                print(f"  rsi={ctx.Rsi:#018x} rdi={ctx.Rdi:#018x} rbp={ctx.Rbp:#018x} rsp={ctx.Rsp:#018x}")
                print(f"  r8={ctx.R8:#018x}  r9={ctx.R9:#018x}  r10={ctx.R10:#018x} r11={ctx.R11:#018x}")
                print(f"  r12={ctx.R12:#018x} r13={ctx.R13:#018x} r14={ctx.R14:#018x} r15={ctx.R15:#018x}")
                if ec == 0xC0000005 and rec.NumberParameters >= 2:
                    kind = rec.ExceptionInformation[0]
                    kind_str = {0: "read", 1: "write", 8: "execute"}.get(kind, f"unknown({kind})")
                    fault_addr = rec.ExceptionInformation[1]
                    print(f"  {kind_str} of 0x{fault_addr:016x}")
                if stack_addrs:
                    stack_str = " ".join(f"[rsp+{off:#x}]={val:#018x}" for off, val in stack_addrs[:8])
                    print(f"  stack: {stack_str}")

                # ---- Special-case: fix base+index fault at ELF entry stub ----
                # mov %r9, 0x1998(%rdi,%rax,1) where rax is a large index that
                # overflows the scratch region. Zero rax so address = rdi + 0x1998
                # (same page as rdi + 0x1990 which was just read successfully).
                # Also skip the next instruction (movq $0x2, 0x19a0(%rdi,%rax,1))
                # which has the same base+index addressing issue.
                if ec == 0xC0000005 and ea == 0x1401a92d1 and rec.NumberParameters >= 2:
                    fault_addr = rec.ExceptionInformation[1]
                    # Verify: faultAddr == rdi + rax + 0x1998
                    expected = ctx.Rdi + ctx.Rax + 0x1998
                    if expected == fault_addr:
                        print(f"  [FIX] Zeroing RAX ({ctx.Rax:#018x} -> 0) so [rdi+0x1998] = {ctx.Rdi + 0x1998:#018x}")
                        ctx.Rax = 0
                        # Skip both write instructions (0x1401a92d1 and 0x1401a92d9)
                        # to avoid the same base+index fault on the next instruction
                        ctx.Rip = 0x1401a92e5
                        set_ctx(hTh, ctx)
                        kernel32.CloseHandle(hTh)
                        cont_status = DBG_CONTINUE
                        kernel32.ContinueDebugEvent(event.dwProcessId, event.dwThreadId, cont_status)
                        continue

                kernel32.CloseHandle(hTh)

                # Always pass access violations to VEH handler (DBG_EXCEPTION_NOT_HANDLED)
                cont_status = DBG_CONTINUE if ec == 0x80000003 else DBG_EXCEPTION_NOT_HANDLED

        # ------------------------------------------------------------------ #
        # Thread events                                                       #
        # ------------------------------------------------------------------ #
        elif code == CREATE_THREAD_DEBUG_EVENT:
            pass   # could log if needed

        elif code == EXIT_PROCESS_DEBUG_EVENT:
            exit_code = event.u.ExitProcess
            print(f"[ExitProcess] exit_code=0x{exit_code:08x} ({exit_code})")
            kernel32.ContinueDebugEvent(event.dwProcessId, event.dwThreadId, DBG_CONTINUE)
            break

        kernel32.ContinueDebugEvent(event.dwProcessId, event.dwThreadId, cont_status)


if __name__ == '__main__':
    exe = sys.argv[1] if len(sys.argv) > 1 else r"C:\PS4\export_Limbo.PS4-PRELUDE\app.exe"
    cwd = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(exe)
    trace(exe, cwd)
