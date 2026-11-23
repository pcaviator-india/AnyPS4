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

BP_NAMES = {
    WAIT_SEMA_VA:   'WaitSema  ',
    SIGNAL_SEMA_VA: 'SignalSema',
    CREATE_SEMA_VA: 'CreateSema',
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

            # ---- All other exceptions — passthrough (original behaviour) ---- #
            else:
                key   = (ec, ea)
                cnt   = exc_count.get(key, 0) + 1
                exc_count[key] = cnt
                first_str = "first-chance" if first else "SECOND-CHANCE (UNHANDLED)"
                if cnt <= 5 or not first:
                    print(f"[Exception #{cnt}] code=0x{ec:08x} at 0x{ea:016x} ({first_str})")
                    if ec == 0xC0000005 and rec.NumberParameters >= 2:
                        kind = "read" if rec.ExceptionInformation[0] == 0 else "write" if rec.ExceptionInformation[0] == 1 else "execute"
                        fault_addr = rec.ExceptionInformation[1]
                        print(f"            Access violation {kind} at 0x{fault_addr:016x}")
                        mbi = MEMORY_BASIC_INFORMATION()
                        if kernel32.VirtualQueryEx(hProcess, ctypes.c_void_p(fault_addr), ctypes.byref(mbi), ctypes.sizeof(mbi)):
                            state_str = {0x1000: 'MEM_COMMIT', 0x2000: 'MEM_RESERVE', 0x10000: 'MEM_FREE'}.get(mbi.State, hex(mbi.State))
                            prot_str = hex(mbi.Protect)
                            alloc_prot = hex(mbi.AllocationProtect)
                            print(f"            VirtualQuery: Base=0x{mbi.BaseAddress or 0:016x} Size=0x{mbi.RegionSize:x} State={state_str} Protect={prot_str} AllocProt={alloc_prot}")
                        hTh = kernel32.OpenThread(THREAD_ALL_ACCESS, False, tid)
                        if hTh:
                            ctx = get_ctx(hTh)
                            print(f"            Registers: rax=0x{ctx.Rax:016x} rbx=0x{ctx.Rbx:016x} r14=0x{ctx.R14:016x} r15=0x{ctx.R15:016x} rsp=0x{ctx.Rsp:016x} rbp=0x{ctx.Rbp:016x}")
                            # Inspect string 2 at rax
                            buf = ctypes.create_string_buffer(64)
                            br = ctypes.c_size_t()
                            if kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(ctx.Rax), buf, 64, ctypes.byref(br)):
                                print(f"            String at rax: {buf.raw[:br.value].split(b'\\x00')[0]}")
                            # Try reading at unsigned r14 + (r15 & 0xffffffff)
                            unsigned_addr = ctx.R14 + (ctx.R15 & 0xFFFFFFFF)
                            print(f"            Unsigned target (r14 + r15_u32): 0x{unsigned_addr:016x}")
                            if kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(unsigned_addr), buf, 64, ctypes.byref(br)):
                                print(f"            String at unsigned target: {buf.raw[:br.value].split(b'\\x00')[0]}")
                            else:
                                print(f"            ReadProcessMemory at 0x{unsigned_addr:016x} failed: {ctypes.get_last_error()}")
                            # Also try reading directly at r15 & 0xffffffff
                            u32_raw = ctx.R15 & 0xFFFFFFFF
                            print(f"            Raw u32 target: 0x{u32_raw:016x}")
                            if kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(u32_raw), buf, 64, ctypes.byref(br)):
                                print(f"            String at raw u32: {buf.raw[:br.value].split(b'\\x00')[0]}")
                            else:
                                print(f"            ReadProcessMemory at 0x{u32_raw:016x} failed: {ctypes.get_last_error()}")
                            # Inspect stack around rbp
                            stack_buf = (ctypes.c_uint64 * 16)()
                            if kernel32.ReadProcessMemory(hProcess, ctypes.c_void_p(ctx.Rsp), stack_buf, 128, ctypes.byref(br)):
                                print(f"            Stack values from rsp:")
                                for si in range(8):
                                    print(f"              [rsp+{si*8:02x}] = 0x{stack_buf[si]:016x}")
                            kernel32.CloseHandle(hTh)
                elif cnt == 6:
                    print(f"[Exception] ... suppressing further code=0x{ec:08x} at 0x{ea:016x} ...")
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
