#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstdio>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "SceTypes.hpp"
#include "prx/libc/include/General.hpp"
#include "prx/libc/include/HeapDiagnostics.hpp"

uint32_t Need_sceLibc = 1;

extern "C" {

    int APS5_VABI _ZSt13_Execute_onceRSt9once_flagPFiPvS1_PS1_ES1__nid_postfix(int*, int (APS5_VABI *)(void*, void*, void**), void*);

    int APS5_VABI std_execute_once_nid_postfix(int* flag, int (APS5_VABI *func)(void*, void*, void**), void* arg) {
        return _ZSt13_Execute_onceRSt9once_flagPFiPvS1_PS1_ES1__nid_postfix(flag, func, arg);
    }

    void APS5_VABI LibcHeapGetTraceInfo_nid_postfix(LibcHeapInfo* info) {
        LibcHeapTraceInfo_nid_no_patch(info);
    }

// Dead import of Cyberpunk 2077 (PPSA04029): no call sites, but the
// Windows loader resolves imports strictly, so it must be present.
int APS5_VABI _ZSt14_Atomic_assertPKcS0__nid_postfix() {
 NotImplemented_nid_no_patch(__func__);
 return 0;
}


APS5_EXPORT("H2e8t5ScQGc", libc___cxa_finalize);
void APS5_VABI libc___cxa_finalize(void* dsoHandle) {
    CxaFinalize_nid_no_patch(dsoHandle);
}

// PS4 NID-alias tables: map PS4-imported NIDs to existing libc
// implementations. NIDs computed from PS4 symbol names (same SHA1+suffix
// scheme as PS5); PS4 games importing by these NIDs resolve here.
APS5_EXPORT("Q3VBxCXhUHs", memcpy_nid_postfix);
APS5_EXPORT("8zTFvBIAIN8", memset_nid_postfix);
APS5_EXPORT("j4ViWNHEgww", strlen_nid_postfix);
APS5_EXPORT("Ovb2dSJOAuE", strcmp_nid_postfix);
APS5_EXPORT("aesyjrHVWy4", strncmp_nid_postfix);
APS5_EXPORT("kiZSXIWd9vg", strcpy_nid_postfix);
APS5_EXPORT("6sJWiWSRuqk", strncpy_nid_postfix);
APS5_EXPORT("gQX+4GDQjpM", malloc_nid_postfix);
APS5_EXPORT("tIhsqj0qsFE", free_nid_postfix);
APS5_EXPORT("2X5agFjKxMc", calloc_nid_postfix);
APS5_EXPORT("Y7aJ1uydPMo", realloc_nid_postfix);
APS5_EXPORT("hcuQgD53UxM", printf_nid_postfix);
APS5_EXPORT("tcVi5SivF7Q", sprintf_nid_postfix);
APS5_EXPORT("eLdDw6l0-bU", snprintf_nid_postfix);
APS5_EXPORT("jbz9I9vkqkk", vsprintf_nid_postfix);
APS5_EXPORT("Q2V+iqvjgC0", vsnprintf_nid_postfix);

// PS4 imports with no libc implementation yet: provide stubs so the
// import resolves rather than failing at load time.
APS5_EXPORT("wuCroIGjt2g", open_stub);
int APS5_VABI open_stub(const char* path, int flags, ...) {
    (void)path;
    (void)flags;
    NotImplemented_nid_no_patch("open_stub");
    return -1;
}

APS5_EXPORT("bY-PO6JhzhQ", close_stub);
int APS5_VABI close_stub(int fd) {
    (void)fd;
    NotImplemented_nid_no_patch("close_stub");
    return -1;
}

APS5_EXPORT("AqBioC2vF3I", read_stub);
int APS5_VABI read_stub(int fd, void* buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    NotImplemented_nid_no_patch("read_stub");
    return -1;
}

APS5_EXPORT("FN4gaPmuFV8", write_stub);
int APS5_VABI write_stub(int fd, const void* buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    NotImplemented_nid_no_patch("write_stub");
    return -1;
}

APS5_EXPORT("uMei1W9uyNo", exit_stub);
[[noreturn]] void APS5_VABI exit_stub(int status) {
    (void)status;
    NotImplemented_nid_no_patch("exit_stub");
    std::abort();
}

APS5_EXPORT("L1SBTkC+Cvw", abort_stub);
[[noreturn]] void APS5_VABI abort_stub(void) {
    NotImplemented_nid_no_patch("abort_stub");
    std::abort();
}

// PS4 semantic shims: mmap/threads stubs so PS4 game imports resolve.
// Return safe defaults (MAP_FAILED / -1) so callers can detect failure.
APS5_EXPORT("BPE9s9vQQXo", mmap_stub);
void* APS5_VABI mmap_stub(void* addr, std::size_t len, int prot, int flags, int fd, std::int64_t offset) {
    (void)addr;
    (void)len;
    (void)prot;
    (void)flags;
    (void)fd;
    (void)offset;
    NotImplemented_nid_no_patch("mmap_stub");
    return reinterpret_cast<void*>(-1);  // MAP_FAILED
}

APS5_EXPORT("UqDGjXA5yUM", munmap_stub);
int APS5_VABI munmap_stub(void* addr, std::size_t len) {
    (void)addr;
    (void)len;
    NotImplemented_nid_no_patch("munmap_stub");
    return -1;
}

APS5_EXPORT("YQOfxL4QfeU", mprotect_stub);
int APS5_VABI mprotect_stub(void* addr, std::size_t len, int prot) {
    (void)addr;
    (void)len;
    (void)prot;
    NotImplemented_nid_no_patch("mprotect_stub");
    return -1;
}

APS5_EXPORT("OxhIB8LB-PQ", pthread_create_stub);
int APS5_VABI pthread_create_stub(unsigned long* thread, const void* attr, void* (*start_routine)(void*), void* arg) {
    (void)thread;
    (void)attr;
    (void)start_routine;
    (void)arg;
    NotImplemented_nid_no_patch("pthread_create_stub");
    return -1;  // ENOSYS/EAGAIN equivalent
}

// PS4 import with no known implementation: provide stub so the import
// resolves rather than failing at load time. NID WslcK1FQcGI is unresolved
// by existing stubs; this stub allows the game to proceed past it.
// The APS5_EXPORT macro creates WslcK1FQcGI_nid_no_patch_cut; the NID
// patcher strips _nid_no_patch_cut to produce WslcK1FQcGI.
APS5_EXPORT("WslcK1FQcGI", unknown_WslcK1FQcGI_stub);
int APS5_VABI unknown_WslcK1FQcGI_stub() {
    NotImplemented_nid_no_patch("unknown_WslcK1FQcGI_stub");
    return 0;
}
    APS5_EXPORT("St4apgcBNfo", unknown_St4apgcBNfo_stub);
    int APS5_VABI unknown_St4apgcBNfo_stub(void) {
        NotImplemented_nid_no_patch("unknown_St4apgcBNfo_stub");
        return 0;
    }

    APS5_EXPORT("0z45PIH+SNI", unknown_0z45PIH_SNI_stub);
    int APS5_VABI unknown_0z45PIH_SNI_stub(void) {
        NotImplemented_nid_no_patch("unknown_0z45PIH_SNI_stub");
        return 0;
    }

    APS5_EXPORT("BMR4F-Uek3E", unknown_BMR4F_Uek3E_stub);
    int APS5_VABI unknown_BMR4F_Uek3E_stub(void) {
        NotImplemented_nid_no_patch("unknown_BMR4F_Uek3E_stub");
        return 0;
    }

    APS5_EXPORT("VwadwBBBJ80", unknown_VwadwBBBJ80_stub);
    int APS5_VABI unknown_VwadwBBBJ80_stub(void) {
        NotImplemented_nid_no_patch("unknown_VwadwBBBJ80_stub");
        return 0;
    }

    APS5_EXPORT("S1GkePI17zQ", unknown_S1GkePI17zQ_stub);
    int APS5_VABI unknown_S1GkePI17zQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_S1GkePI17zQ_stub");
        return 0;
    }

    APS5_EXPORT("xENtRue8dpI", unknown_xENtRue8dpI_stub);
    int APS5_VABI unknown_xENtRue8dpI_stub(void) {
        NotImplemented_nid_no_patch("unknown_xENtRue8dpI_stub");
        return 0;
    }


    APS5_EXPORT("mpxAdqW7dKY", unknown_mpxAdqW7dKY_stub);
    int APS5_VABI unknown_mpxAdqW7dKY_stub(void) {
        NotImplemented_nid_no_patch("unknown_mpxAdqW7dKY_stub");
        return 0;
    }

    APS5_EXPORT("2xxUtuC-RzE", unknown_2xxUtuC_RzE_stub);
    int APS5_VABI unknown_2xxUtuC_RzE_stub(void) {
        NotImplemented_nid_no_patch("unknown_2xxUtuC_RzE_stub");
        return 0;
    }

    APS5_EXPORT("tIYf0W5VTi8", unknown_tIYf0W5VTi8_stub);
    int APS5_VABI unknown_tIYf0W5VTi8_stub(void) {
        NotImplemented_nid_no_patch("unknown_tIYf0W5VTi8_stub");
        return 0;
    }

    APS5_EXPORT("oARLr0ca9N8", unknown_oARLr0ca9N8_stub);
    int APS5_VABI unknown_oARLr0ca9N8_stub(void) {
        // Unknown NID: safe no-op returning 0. Resolve the real symbol when
        // identified (not found in nid_db.xml or by brute-forcing 363+ symbol names).
        return 0;
        return 0;
    }

    APS5_EXPORT("hdpVEUDFW3s", unknown_hdpVEUDFW3s_stub);
    int APS5_VABI unknown_hdpVEUDFW3s_stub(uint64_t poolSize) {
#ifdef _WIN32
        using Fn = int (APS5_VABI *)(uint64_t);
        static Fn s_fn = nullptr;
        static bool s_init = false;
        if (!s_init) {
            s_init = true;
            HMODULE h = GetModuleHandleW(L"libSceSsl.prx");
            if (!h) h = LoadLibraryW(L"libs/libSceSsl.prx");
            if (!h) h = LoadLibraryW(L"libSceSsl.prx");
            if (h) {
                s_fn = reinterpret_cast<Fn>(GetProcAddress(h, "hdpVEUDFW3s"));
                if (!s_fn) s_fn = reinterpret_cast<Fn>(GetProcAddress(h, "sceSslInit_nid_postfix"));
            }
        }
        if (s_fn) return s_fn(poolSize);
#endif
        return 1; // Default valid SSL context handle
    }

    APS5_EXPORT("G3AnLNdRBjE", unknown_G3AnLNdRBjE_stub);
    int APS5_VABI unknown_G3AnLNdRBjE_stub(void) {
        NotImplemented_nid_no_patch("unknown_G3AnLNdRBjE_stub");
        return 0;
    }

    APS5_EXPORT("RQOqDbk3bSU", unknown_RQOqDbk3bSU_stub);
    int APS5_VABI unknown_RQOqDbk3bSU_stub(void) {
        NotImplemented_nid_no_patch("unknown_RQOqDbk3bSU_stub");
        return 0;
    }

    APS5_EXPORT("lU9YRFsgwSU", unknown_lU9YRFsgwSU_stub);
    int APS5_VABI unknown_lU9YRFsgwSU_stub(void) {
        NotImplemented_nid_no_patch("unknown_lU9YRFsgwSU_stub");
        return 0;
    }

    APS5_EXPORT("kLB5aGoUJXg", unknown_kLB5aGoUJXg_stub);
    int APS5_VABI unknown_kLB5aGoUJXg_stub(void) {
        NotImplemented_nid_no_patch("unknown_kLB5aGoUJXg_stub");
        return 0;
    }

    struct SceVideoOutBufferAttributeLegacy {
        uint32_t pixelFormat;
        uint32_t tilingMode;
        int32_t aspectRatio;
        uint32_t width;
        uint32_t height;
        uint32_t pitchInPixel;
        uint32_t option;
        uint32_t reserved0;
        uint64_t reserved1;
    };

    APS5_EXPORT("i6-sR91Wt-4", unknown_i6_sR91Wt_4_stub);
    void APS5_VABI unknown_i6_sR91Wt_4_stub(
        SceVideoOutBufferAttributeLegacy* attribute, 
        uint32_t pixelFormat,
        uint32_t tilingMode, 
        uint32_t aspectRatio, 
        uint32_t width,
        uint32_t height, 
        uint32_t pitchInPixel
    ) {
        if (!attribute) return;
        std::memset(attribute, 0, sizeof(*attribute));
        attribute->pixelFormat = pixelFormat;
        attribute->tilingMode = tilingMode;
        attribute->aspectRatio = aspectRatio;
        attribute->width = width;
        attribute->height = height;
        attribute->pitchInPixel = pitchInPixel;
        attribute->option = 0;
        std::printf("[AnyPS4 VideoOut] sceVideoOutSetBufferAttribute: %ux%u format=0x%08x tiling=%u pitch=%u\n",
                    width, height, pixelFormat, tilingMode, pitchInPixel);
        std::fflush(stdout);
    }

    APS5_EXPORT("w3BY+tAEiQY", unknown_w3BY_tAEiQY_stub);
    int APS5_VABI unknown_w3BY_tAEiQY_stub(
        int handle, 
        int startIndex, 
        void* const* addresses,
        int bufferNum, 
        const SceVideoOutBufferAttributeLegacy* attribute
    ) {
        std::printf("[AnyPS4 VideoOut] sceVideoOutRegisterBuffers: handle=%d startIndex=%d bufferNum=%d attr=%p\n",
                    handle, startIndex, bufferNum, (const void*)attribute);
        if (attribute) {
            std::printf("  size: %ux%u format=0x%08x tiling=%u pitch=%u\n",
                        attribute->width, attribute->height, attribute->pixelFormat, attribute->tilingMode, attribute->pitchInPixel);
        }
        if (addresses) {
            for (int i = 0; i < bufferNum; i++) {
                std::printf("  buffer[%d] = %p\n", i, addresses[i]);
            }
        }
        std::fflush(stdout);

#ifdef _WIN32
        using SceVideoOutRegisterBuffers2Fn = int (APS5_VABI *)(
            int handle, int setIndex, int bufferIndexStart, 
            const VideoOutBuffers* buffers, int bufferNum, 
            const VideoOutBufferAttribute2* attribute, int category, void* option
        );
        static SceVideoOutRegisterBuffers2Fn s_regBuffers2 = nullptr;
        static bool s_resolvedReg = false;
        if (!s_resolvedReg) {
            s_resolvedReg = true;
            HMODULE h = GetModuleHandleW(L"libSceVideoOut.prx");
            if (!h) h = LoadLibraryW(L"libs/libSceVideoOut.prx");
            if (!h) h = LoadLibraryW(L"libSceVideoOut.prx");
            if (h) {
                s_regBuffers2 = reinterpret_cast<SceVideoOutRegisterBuffers2Fn>(
                    reinterpret_cast<void*>(GetProcAddress(h, "rKBUtgRrtbk"))
                );
                if (!s_regBuffers2) {
                    s_regBuffers2 = reinterpret_cast<SceVideoOutRegisterBuffers2Fn>(
                        reinterpret_cast<void*>(GetProcAddress(h, "sceVideoOutRegisterBuffers2"))
                    );
                }
            }
            std::printf("[AnyPS4 VideoOut] Resolved sceVideoOutRegisterBuffers2 = %p\n", (void*)s_regBuffers2);
            std::fflush(stdout);
        }

        if (s_regBuffers2 && attribute && addresses) {
            VideoOutBufferAttribute2 attr2{};
            uint64_t format = attribute->pixelFormat;
            if ((format & 0xFFFFFFFF00000000ULL) == 0 && format != 0) {
                format = format << 32;
            }
            attr2.pixel_format = format;
            attr2.tiling_mode = attribute->tilingMode;
            attr2.aspect_ratio = 0;
            attr2.width = attribute->width;
            attr2.height = attribute->height;
            attr2.pitch_in_pixel = (attribute->tilingMode == 0) ? 0 : attribute->pitchInPixel;
            attr2.option = 0;

            std::vector<VideoOutBuffers> bufs(bufferNum);
            for (int i = 0; i < bufferNum; i++) {
                bufs[i].data = addresses[i];
                bufs[i].metadata = nullptr;
                bufs[i].reserved[0] = nullptr;
                bufs[i].reserved[1] = nullptr;
            }
            try {
                int res = s_regBuffers2(handle, 0, startIndex, bufs.data(), bufferNum, &attr2, 0, nullptr);
                std::printf("[AnyPS4 VideoOut] sceVideoOutRegisterBuffers2 returned %d\n", res);
                std::fflush(stdout);
                return res;
            } catch (const std::exception& e) {
                std::printf("[AnyPS4 VideoOut] sceVideoOutRegisterBuffers2 threw: %s\n", e.what());
                std::fflush(stdout);
                return 0;
            }
        }
#endif
        return 0;
    }

    APS5_EXPORT("GWnWQNXZH5M", unknown_GWnWQNXZH5M_stub);
    int APS5_VABI unknown_GWnWQNXZH5M_stub(void) {
        NotImplemented_nid_no_patch("unknown_GWnWQNXZH5M_stub");
        return 0;
    }

    APS5_EXPORT("gW8qyjYrUbk", unknown_gW8qyjYrUbk_stub);
    int APS5_VABI unknown_gW8qyjYrUbk_stub(void) {
        NotImplemented_nid_no_patch("unknown_gW8qyjYrUbk_stub");
        return 0;
    }

    APS5_EXPORT("K9tlODTQx3c", unknown_K9tlODTQx3c_stub);
    int APS5_VABI unknown_K9tlODTQx3c_stub(void) {
        NotImplemented_nid_no_patch("unknown_K9tlODTQx3c_stub");
        return 0;
    }

    APS5_EXPORT("dK8-SgYf6r4", unknown_dK8_SgYf6r4_stub);
    int APS5_VABI unknown_dK8_SgYf6r4_stub(void) {
        NotImplemented_nid_no_patch("unknown_dK8_SgYf6r4_stub");
        return 0;
    }

    APS5_EXPORT("MA9vSt7JImY", unknown_MA9vSt7JImY_stub);
    int APS5_VABI unknown_MA9vSt7JImY_stub(void) {
        NotImplemented_nid_no_patch("unknown_MA9vSt7JImY_stub");
        return 0;
    }

    APS5_EXPORT("8MqwVJd-cSY", unknown_8MqwVJd_cSY_stub);
    int APS5_VABI unknown_8MqwVJd_cSY_stub(void) {
        NotImplemented_nid_no_patch("unknown_8MqwVJd_cSY_stub");
        return 0;
    }

    APS5_EXPORT("-o8Vy6K2H-g", unknown__o8Vy6K2H_g_stub);
    int APS5_VABI unknown__o8Vy6K2H_g_stub(void) {
        NotImplemented_nid_no_patch("unknown__o8Vy6K2H_g_stub");
        return 0;
    }

    APS5_EXPORT("kRbUAm1Du+g", unknown_kRbUAm1Du_g_stub);
    int APS5_VABI unknown_kRbUAm1Du_g_stub(void) {
        NotImplemented_nid_no_patch("unknown_kRbUAm1Du_g_stub");
        return 0;
    }

    APS5_EXPORT("5-UHpg8s00I", unknown_5_UHpg8s00I_stub);
    int APS5_VABI unknown_5_UHpg8s00I_stub(void) {
        NotImplemented_nid_no_patch("unknown_5_UHpg8s00I_stub");
        return 0;
    }

    APS5_EXPORT("ZzkCpCDDeIE", unknown_ZzkCpCDDeIE_stub);
    int APS5_VABI unknown_ZzkCpCDDeIE_stub(void) {
        NotImplemented_nid_no_patch("unknown_ZzkCpCDDeIE_stub");
        return 0;
    }

    APS5_EXPORT("6hUKoSNxGHM", unknown_6hUKoSNxGHM_stub);
    int APS5_VABI unknown_6hUKoSNxGHM_stub(void) {
        NotImplemented_nid_no_patch("unknown_6hUKoSNxGHM_stub");
        return 0;
    }

    APS5_EXPORT("ApblR7nulzY", unknown_ApblR7nulzY_stub);
    int APS5_VABI unknown_ApblR7nulzY_stub(void) {
        NotImplemented_nid_no_patch("unknown_ApblR7nulzY_stub");
        return 0;
    }

    APS5_EXPORT("2YcKd7nB+Ag", unknown_2YcKd7nB_Ag_stub);
    int APS5_VABI unknown_2YcKd7nB_Ag_stub(void) {
        NotImplemented_nid_no_patch("unknown_2YcKd7nB_Ag_stub");
        return 0;
    }

    APS5_EXPORT("JRL5HQ04IFM", unknown_JRL5HQ04IFM_stub);
    int APS5_VABI unknown_JRL5HQ04IFM_stub(void) {
        NotImplemented_nid_no_patch("unknown_JRL5HQ04IFM_stub");
        return 0;
    }

    APS5_EXPORT("ALj-caXHUZI", unknown_ALj_caXHUZI_stub);
    int APS5_VABI unknown_ALj_caXHUZI_stub(void) {
        NotImplemented_nid_no_patch("unknown_ALj_caXHUZI_stub");
        return 0;
    }

    APS5_EXPORT("hqynGeY-OR8", unknown_hqynGeY_OR8_stub);
    int APS5_VABI unknown_hqynGeY_OR8_stub(void) {
        NotImplemented_nid_no_patch("unknown_hqynGeY_OR8_stub");
        return 0;
    }

    APS5_EXPORT("leypPkXymaA", unknown_leypPkXymaA_stub);
    int APS5_VABI unknown_leypPkXymaA_stub(void) {
        NotImplemented_nid_no_patch("unknown_leypPkXymaA_stub");
        return 0;
    }

    APS5_EXPORT("ngZMooSt-ys", unknown_ngZMooSt_ys_stub);
    int APS5_VABI unknown_ngZMooSt_ys_stub(void) {
        NotImplemented_nid_no_patch("unknown_ngZMooSt_ys_stub");
        return 0;
    }

    APS5_EXPORT("30Zxe35LtBg", unknown_30Zxe35LtBg_stub);
    int APS5_VABI unknown_30Zxe35LtBg_stub(void) {
        NotImplemented_nid_no_patch("unknown_30Zxe35LtBg_stub");
        return 0;
    }

    APS5_EXPORT("s+0pSDvfJkk", unknown_s_0pSDvfJkk_stub);
    int APS5_VABI unknown_s_0pSDvfJkk_stub(void) {
        NotImplemented_nid_no_patch("unknown_s_0pSDvfJkk_stub");
        return 0;
    }

    APS5_EXPORT("zGaiJod9Vic", unknown_zGaiJod9Vic_stub);
    int APS5_VABI unknown_zGaiJod9Vic_stub(void) {
        NotImplemented_nid_no_patch("unknown_zGaiJod9Vic_stub");
        return 0;
    }

    APS5_EXPORT("Nz-ZE7ur32I", unknown_Nz_ZE7ur32I_stub);
    int APS5_VABI unknown_Nz_ZE7ur32I_stub(void) {
        NotImplemented_nid_no_patch("unknown_Nz_ZE7ur32I_stub");
        return 0;
    }

    APS5_EXPORT("mtqDK9zkoIE", unknown_mtqDK9zkoIE_stub);
    int APS5_VABI unknown_mtqDK9zkoIE_stub(void) {
        NotImplemented_nid_no_patch("unknown_mtqDK9zkoIE_stub");
        return 0;
    }

    APS5_EXPORT("d2yn9y60yEU", unknown_d2yn9y60yEU_stub);
    int APS5_VABI unknown_d2yn9y60yEU_stub(void) {
        NotImplemented_nid_no_patch("unknown_d2yn9y60yEU_stub");
        return 0;
    }

    APS5_EXPORT("GXbL5lvDALs", unknown_GXbL5lvDALs_stub);
    int APS5_VABI unknown_GXbL5lvDALs_stub(void) {
        NotImplemented_nid_no_patch("unknown_GXbL5lvDALs_stub");
        return 0;
    }

    APS5_EXPORT("xYN7D+8y-KA", unknown_xYN7D_8y_KA_stub);
    int APS5_VABI unknown_xYN7D_8y_KA_stub(void) {
        NotImplemented_nid_no_patch("unknown_xYN7D_8y_KA_stub");
        return 0;
    }

    APS5_EXPORT("p+2EnxmaAMM", unknown_p_2EnxmaAMM_stub);
    int APS5_VABI unknown_p_2EnxmaAMM_stub(void) {
        NotImplemented_nid_no_patch("unknown_p_2EnxmaAMM_stub");
        return 0;
    }

    APS5_EXPORT("0UMeWRGnZKA", unknown_0UMeWRGnZKA_stub);
    int APS5_VABI unknown_0UMeWRGnZKA_stub(void) {
        NotImplemented_nid_no_patch("unknown_0UMeWRGnZKA_stub");
        return 0;
    }

    APS5_EXPORT("7vjNQ6Z1op0", unknown_7vjNQ6Z1op0_stub);
    int APS5_VABI unknown_7vjNQ6Z1op0_stub(void) {
        NotImplemented_nid_no_patch("unknown_7vjNQ6Z1op0_stub");
        return 0;
    }

    APS5_EXPORT("tHD5FPFXtu4", unknown_tHD5FPFXtu4_stub);
    int APS5_VABI unknown_tHD5FPFXtu4_stub(void) {
        NotImplemented_nid_no_patch("unknown_tHD5FPFXtu4_stub");
        return 0;
    }

    APS5_EXPORT("nNeC3F8-g+4", unknown_nNeC3F8_g_4_stub);
    int APS5_VABI unknown_nNeC3F8_g_4_stub(void) {
        NotImplemented_nid_no_patch("unknown_nNeC3F8_g_4_stub");
        return 0;
    }

    APS5_EXPORT("-f6M4caNe8k", unknown__f6M4caNe8k_stub);
    int APS5_VABI unknown__f6M4caNe8k_stub(void) {
        NotImplemented_nid_no_patch("unknown__f6M4caNe8k_stub");
        return 0;
    }

    APS5_EXPORT("10t3e5+JPnU", unknown_10t3e5_JPnU_stub);
    int APS5_VABI unknown_10t3e5_JPnU_stub(void) {
        NotImplemented_nid_no_patch("unknown_10t3e5_JPnU_stub");
        return 0;
    }

    APS5_EXPORT("fQQfP87I7hs", unknown_fQQfP87I7hs_stub);
    int APS5_VABI unknown_fQQfP87I7hs_stub(void) {
        NotImplemented_nid_no_patch("unknown_fQQfP87I7hs_stub");
        return 0;
    }

    APS5_EXPORT("ajvzc8e2upo", unknown_ajvzc8e2upo_stub);
    int APS5_VABI unknown_ajvzc8e2upo_stub(void) {
        NotImplemented_nid_no_patch("unknown_ajvzc8e2upo_stub");
        return 0;
    }

    APS5_EXPORT("vT9xhqPO6+0", unknown_vT9xhqPO6_0_stub);
    int APS5_VABI unknown_vT9xhqPO6_0_stub(void) {
        NotImplemented_nid_no_patch("unknown_vT9xhqPO6_0_stub");
        return 0;
    }

    APS5_EXPORT("q7GK98-nYSE", unknown_q7GK98_nYSE_stub);
    int APS5_VABI unknown_q7GK98_nYSE_stub(void) {
        NotImplemented_nid_no_patch("unknown_q7GK98_nYSE_stub");
        return 0;
    }

    APS5_EXPORT("9NwVTF2r-To", unknown_9NwVTF2r_To_stub);
    int APS5_VABI unknown_9NwVTF2r_To_stub(void) {
        NotImplemented_nid_no_patch("unknown_9NwVTF2r_To_stub");
        return 0;
    }

    APS5_EXPORT("AGYntkLfXCc", unknown_AGYntkLfXCc_stub);
    int APS5_VABI unknown_AGYntkLfXCc_stub(void) {
        NotImplemented_nid_no_patch("unknown_AGYntkLfXCc_stub");
        return 0;
    }

    APS5_EXPORT("ir5wHm8t4yQ", unknown_ir5wHm8t4yQ_stub);
    int APS5_VABI unknown_ir5wHm8t4yQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_ir5wHm8t4yQ_stub");
        return 0;
    }

    APS5_EXPORT("V6KSpKv9XJE", unknown_V6KSpKv9XJE_stub);
    int APS5_VABI unknown_V6KSpKv9XJE_stub(void) {
        NotImplemented_nid_no_patch("unknown_V6KSpKv9XJE_stub");
        return 0;
    }

    APS5_EXPORT("dMQ+xGvTdqM", unknown_dMQ_xGvTdqM_stub);
    int APS5_VABI unknown_dMQ_xGvTdqM_stub(void) {
        NotImplemented_nid_no_patch("unknown_dMQ_xGvTdqM_stub");
        return 0;
    }

    APS5_EXPORT("wUmwXZHaX1w", unknown_wUmwXZHaX1w_stub);
    int APS5_VABI unknown_wUmwXZHaX1w_stub(void) {
        NotImplemented_nid_no_patch("unknown_wUmwXZHaX1w_stub");
        return 0;
    }

    APS5_EXPORT("VqZX7POg2Mk", unknown_VqZX7POg2Mk_stub);
    int APS5_VABI unknown_VqZX7POg2Mk_stub(void) {
        NotImplemented_nid_no_patch("unknown_VqZX7POg2Mk_stub");
        return 0;
    }

    APS5_EXPORT("gQ6cUriNpgs", unknown_gQ6cUriNpgs_stub);
    int APS5_VABI unknown_gQ6cUriNpgs_stub(void) {
        NotImplemented_nid_no_patch("unknown_gQ6cUriNpgs_stub");
        return 0;
    }

    APS5_EXPORT("BD6kfx442Do", unknown_BD6kfx442Do_stub);
    int APS5_VABI unknown_BD6kfx442Do_stub(void) {
        NotImplemented_nid_no_patch("unknown_BD6kfx442Do_stub");
        return 0;
    }

    APS5_EXPORT("S9D8JSYIrjE", unknown_S9D8JSYIrjE_stub);
    int APS5_VABI unknown_S9D8JSYIrjE_stub(void) {
        NotImplemented_nid_no_patch("unknown_S9D8JSYIrjE_stub");
        return 0;
    }

    APS5_EXPORT("SX9IOde7tLo", unknown_SX9IOde7tLo_stub);
    int APS5_VABI unknown_SX9IOde7tLo_stub(void) {
        NotImplemented_nid_no_patch("unknown_SX9IOde7tLo_stub");
        return 0;
    }

    APS5_EXPORT("omVg1AdJGYQ", unknown_omVg1AdJGYQ_stub);
    int APS5_VABI unknown_omVg1AdJGYQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_omVg1AdJGYQ_stub");
        return 0;
    }

    APS5_EXPORT("cmvr0mOCX2Q", unknown_cmvr0mOCX2Q_stub);
    int APS5_VABI unknown_cmvr0mOCX2Q_stub(void) {
        NotImplemented_nid_no_patch("unknown_cmvr0mOCX2Q_stub");
        return 0;
    }

    APS5_EXPORT("iaGdIXzjp80", unknown_iaGdIXzjp80_stub);
    int APS5_VABI unknown_iaGdIXzjp80_stub(void) {
        NotImplemented_nid_no_patch("unknown_iaGdIXzjp80_stub");
        return 0;
    }

    APS5_EXPORT("XvA5KS56wcs", unknown_XvA5KS56wcs_stub);
    int APS5_VABI unknown_XvA5KS56wcs_stub(void) {
        NotImplemented_nid_no_patch("unknown_XvA5KS56wcs_stub");
        return 0;
    }

    APS5_EXPORT("sAxbHhAWMXM", unknown_sAxbHhAWMXM_stub);
    int APS5_VABI unknown_sAxbHhAWMXM_stub(void) {
        NotImplemented_nid_no_patch("unknown_sAxbHhAWMXM_stub");
        return 0;
    }

    APS5_EXPORT("9+g9iOq+7kg", unknown_9_g9iOq_7kg_stub);
    int APS5_VABI unknown_9_g9iOq_7kg_stub(void) {
        NotImplemented_nid_no_patch("unknown_9_g9iOq_7kg_stub");
        return 0;
    }

    APS5_EXPORT("WuuUhuKOxwQ", unknown_WuuUhuKOxwQ_stub);
    int APS5_VABI unknown_WuuUhuKOxwQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_WuuUhuKOxwQ_stub");
        return 0;
    }

    APS5_EXPORT("B6HVJtDYxEE", unknown_B6HVJtDYxEE_stub);
    int APS5_VABI unknown_B6HVJtDYxEE_stub(void) {
        NotImplemented_nid_no_patch("unknown_B6HVJtDYxEE_stub");
        return 0;
    }

    APS5_EXPORT("9GMinneGvk0", unknown_9GMinneGvk0_stub);
    int APS5_VABI unknown_9GMinneGvk0_stub(void) {
        NotImplemented_nid_no_patch("unknown_9GMinneGvk0_stub");
        return 0;
    }

    APS5_EXPORT("b9IYAN2rhlo", unknown_b9IYAN2rhlo_stub);
    int APS5_VABI unknown_b9IYAN2rhlo_stub(void) {
        NotImplemented_nid_no_patch("unknown_b9IYAN2rhlo_stub");
        return 0;
    }

    APS5_EXPORT("X8uNKyVpR1I", unknown_X8uNKyVpR1I_stub);
    int APS5_VABI unknown_X8uNKyVpR1I_stub(void) {
        NotImplemented_nid_no_patch("unknown_X8uNKyVpR1I_stub");
        return 0;
    }

    APS5_EXPORT("va+mHDV+Lwo", unknown_va_mHDV_Lwo_stub);
    int APS5_VABI unknown_va_mHDV_Lwo_stub(void) {
        NotImplemented_nid_no_patch("unknown_va_mHDV_Lwo_stub");
        return 0;
    }

    APS5_EXPORT("mIinAn8TvdY", unknown_mIinAn8TvdY_stub);
    int APS5_VABI unknown_mIinAn8TvdY_stub(void) {
        NotImplemented_nid_no_patch("unknown_mIinAn8TvdY_stub");
        return 0;
    }

    APS5_EXPORT("1yzPk-TN1+0", unknown_1yzPk_TN1_0_stub);
    int APS5_VABI unknown_1yzPk_TN1_0_stub(void) {
        NotImplemented_nid_no_patch("unknown_1yzPk_TN1_0_stub");
        return 0;
    }

    APS5_EXPORT("VFvyuEBlp+A", unknown_VFvyuEBlp_A_stub);
    int APS5_VABI unknown_VFvyuEBlp_A_stub(void) {
        NotImplemented_nid_no_patch("unknown_VFvyuEBlp_A_stub");
        return 0;
    }

    APS5_EXPORT("lgACxYBCgFw", unknown_lgACxYBCgFw_stub);
    int APS5_VABI unknown_lgACxYBCgFw_stub(void) {
        NotImplemented_nid_no_patch("unknown_lgACxYBCgFw_stub");
        return 0;
    }

    APS5_EXPORT("X17DF4uF7Co", unknown_X17DF4uF7Co_stub);
    int APS5_VABI unknown_X17DF4uF7Co_stub(void) {
        NotImplemented_nid_no_patch("unknown_X17DF4uF7Co_stub");
        return 0;
    }

    APS5_EXPORT("tlpXm5KLgqk", unknown_tlpXm5KLgqk_stub);
    int APS5_VABI unknown_tlpXm5KLgqk_stub(void) {
        NotImplemented_nid_no_patch("unknown_tlpXm5KLgqk_stub");
        return 0;
    }

    APS5_EXPORT("LhCPctIICxQ", unknown_LhCPctIICxQ_stub);
    int APS5_VABI unknown_LhCPctIICxQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_LhCPctIICxQ_stub");
        return 0;
    }

    APS5_EXPORT("rJNPJqDCpiI", unknown_rJNPJqDCpiI_stub);
    int APS5_VABI unknown_rJNPJqDCpiI_stub(void) {
        NotImplemented_nid_no_patch("unknown_rJNPJqDCpiI_stub");
        return 0;
    }

    APS5_EXPORT("vbh-MWtjMh4", unknown_vbh_MWtjMh4_stub);
    int APS5_VABI unknown_vbh_MWtjMh4_stub(void) {
        NotImplemented_nid_no_patch("unknown_vbh_MWtjMh4_stub");
        return 0;
    }

    APS5_EXPORT("LLdnqVnnNBQ", unknown_LLdnqVnnNBQ_stub);
    int APS5_VABI unknown_LLdnqVnnNBQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_LLdnqVnnNBQ_stub");
        return 0;
    }

    APS5_EXPORT("-bAjEe-hdCg", unknown__bAjEe_hdCg_stub);
    int APS5_VABI unknown__bAjEe_hdCg_stub(void) {
        NotImplemented_nid_no_patch("unknown__bAjEe_hdCg_stub");
        return 0;
    }

    APS5_EXPORT("s0u30pOfi9Q", unknown_s0u30pOfi9Q_stub);
    int APS5_VABI unknown_s0u30pOfi9Q_stub(void) {
        NotImplemented_nid_no_patch("unknown_s0u30pOfi9Q_stub");
        return 0;
    }

    APS5_EXPORT("IcuECtP3L0E", unknown_IcuECtP3L0E_stub);
    int APS5_VABI unknown_IcuECtP3L0E_stub(void) {
        NotImplemented_nid_no_patch("unknown_IcuECtP3L0E_stub");
        return 0;
    }

    APS5_EXPORT("vycUuYWwilI", unknown_vycUuYWwilI_stub);
    int APS5_VABI unknown_vycUuYWwilI_stub(void) {
        NotImplemented_nid_no_patch("unknown_vycUuYWwilI_stub");
        return 0;
    }

    APS5_EXPORT("8Z2Jc5GvGDI", unknown_8Z2Jc5GvGDI_stub);
    int APS5_VABI unknown_8Z2Jc5GvGDI_stub(void) {
        NotImplemented_nid_no_patch("unknown_8Z2Jc5GvGDI_stub");
        return 0;
    }

    APS5_EXPORT("zk6c65xoyO0", unknown_zk6c65xoyO0_stub);
    int APS5_VABI unknown_zk6c65xoyO0_stub(void) {
        NotImplemented_nid_no_patch("unknown_zk6c65xoyO0_stub");
        return 0;
    }

    APS5_EXPORT("r6MyYJkryz8", unknown_r6MyYJkryz8_stub);
    int APS5_VABI unknown_r6MyYJkryz8_stub(void) {
        NotImplemented_nid_no_patch("unknown_r6MyYJkryz8_stub");
        return 0;
    }

    APS5_EXPORT("Gaxrp3EWY-M", unknown_Gaxrp3EWY_M_stub);
    int APS5_VABI unknown_Gaxrp3EWY_M_stub(void) {
        NotImplemented_nid_no_patch("unknown_Gaxrp3EWY_M_stub");
        return 0;
    }

    APS5_EXPORT("8b2o8RfK620", unknown_8b2o8RfK620_stub);
    int APS5_VABI unknown_8b2o8RfK620_stub(void) {
        NotImplemented_nid_no_patch("unknown_8b2o8RfK620_stub");
        return 0;
    }

    APS5_EXPORT("hks1Z-mbivM", unknown_hks1Z_mbivM_stub);
    int APS5_VABI unknown_hks1Z_mbivM_stub(void) {
        NotImplemented_nid_no_patch("unknown_hks1Z_mbivM_stub");
        return 0;
    }

    APS5_EXPORT("9G7fpmodu1Q", unknown_9G7fpmodu1Q_stub);
    int APS5_VABI unknown_9G7fpmodu1Q_stub(void) {
        NotImplemented_nid_no_patch("unknown_9G7fpmodu1Q_stub");
        return 0;
    }

    APS5_EXPORT("yl2jH6kx6VY", unknown_yl2jH6kx6VY_stub);
    int APS5_VABI unknown_yl2jH6kx6VY_stub(void) {
        NotImplemented_nid_no_patch("unknown_yl2jH6kx6VY_stub");
        return 0;
    }

    APS5_EXPORT("nrvHUJnoOGM", unknown_nrvHUJnoOGM_stub);
    int APS5_VABI unknown_nrvHUJnoOGM_stub(void) {
        NotImplemented_nid_no_patch("unknown_nrvHUJnoOGM_stub");
        return 0;
    }

    APS5_EXPORT("xotzrkLV-aU", unknown_xotzrkLV_aU_stub);
    int APS5_VABI unknown_xotzrkLV_aU_stub(void) {
        NotImplemented_nid_no_patch("unknown_xotzrkLV_aU_stub");
        return 0;
    }

    APS5_EXPORT("VFM4TzMTUPI", unknown_VFM4TzMTUPI_stub);
    int APS5_VABI unknown_VFM4TzMTUPI_stub(void) {
        NotImplemented_nid_no_patch("unknown_VFM4TzMTUPI_stub");
        return 0;
    }

    APS5_EXPORT("FbtukaCjFCM", unknown_FbtukaCjFCM_stub);
    int APS5_VABI unknown_FbtukaCjFCM_stub(void) {
        NotImplemented_nid_no_patch("unknown_FbtukaCjFCM_stub");
        return 0;
    }

    APS5_EXPORT("kyyI+gLshKQ", unknown_kyyI_gLshKQ_stub);
    int APS5_VABI unknown_kyyI_gLshKQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_kyyI_gLshKQ_stub");
        return 0;
    }

    APS5_EXPORT("0+LtsbPVpt8", unknown_0_LtsbPVpt8_stub);
    int APS5_VABI unknown_0_LtsbPVpt8_stub(void) {
        NotImplemented_nid_no_patch("unknown_0_LtsbPVpt8_stub");
        return 0;
    }

    APS5_EXPORT("sZ8FuTrbhUc", unknown_sZ8FuTrbhUc_stub);
    int APS5_VABI unknown_sZ8FuTrbhUc_stub(void) {
        NotImplemented_nid_no_patch("unknown_sZ8FuTrbhUc_stub");
        return 0;
    }

    APS5_EXPORT("K0gxiS+SBho", unknown_K0gxiS_SBho_stub);
    int APS5_VABI unknown_K0gxiS_SBho_stub(void) {
        NotImplemented_nid_no_patch("unknown_K0gxiS_SBho_stub");
        return 0;
    }

    APS5_EXPORT("7IHg-sW3Ez8", unknown_7IHg_sW3Ez8_stub);
    int APS5_VABI unknown_7IHg_sW3Ez8_stub(void) {
        NotImplemented_nid_no_patch("unknown_7IHg_sW3Ez8_stub");
        return 0;
    }

    APS5_EXPORT("BNYc2zKvxyM", unknown_BNYc2zKvxyM_stub);
    int APS5_VABI unknown_BNYc2zKvxyM_stub(void) {
        NotImplemented_nid_no_patch("unknown_BNYc2zKvxyM_stub");
        return 0;
    }

    APS5_EXPORT("V4EVrruHuy8", unknown_V4EVrruHuy8_stub);
    int APS5_VABI unknown_V4EVrruHuy8_stub(void) {
        NotImplemented_nid_no_patch("unknown_V4EVrruHuy8_stub");
        return 0;
    }

    APS5_EXPORT("wLaxchvEEnk", unknown_wLaxchvEEnk_stub);
    int APS5_VABI unknown_wLaxchvEEnk_stub(void) {
        NotImplemented_nid_no_patch("unknown_wLaxchvEEnk_stub");
        return 0;
    }

    APS5_EXPORT("-p97-goGFC4", unknown__p97_goGFC4_stub);
    int APS5_VABI unknown__p97_goGFC4_stub(void) {
        NotImplemented_nid_no_patch("unknown__p97_goGFC4_stub");
        return 0;
    }

    APS5_EXPORT("owxYieafJSM", unknown_owxYieafJSM_stub);
    int APS5_VABI unknown_owxYieafJSM_stub(void) {
        NotImplemented_nid_no_patch("unknown_owxYieafJSM_stub");
        return 0;
    }

    APS5_EXPORT("a0+h8BwDUUA", unknown_a0_h8BwDUUA_stub);
    int APS5_VABI unknown_a0_h8BwDUUA_stub(void) {
        NotImplemented_nid_no_patch("unknown_a0_h8BwDUUA_stub");
        return 0;
    }

    APS5_EXPORT("YYs7Nb1n3rM", unknown_YYs7Nb1n3rM_stub);
    int APS5_VABI unknown_YYs7Nb1n3rM_stub(void) {
        NotImplemented_nid_no_patch("unknown_YYs7Nb1n3rM_stub");
        return 0;
    }

    APS5_EXPORT("6p9jvljuvsw", unknown_6p9jvljuvsw_stub);
    int APS5_VABI unknown_6p9jvljuvsw_stub(void) {
        NotImplemented_nid_no_patch("unknown_6p9jvljuvsw_stub");
        return 0;
    }

    APS5_EXPORT("iCq5xW5KQW4", unknown_iCq5xW5KQW4_stub);
    int APS5_VABI unknown_iCq5xW5KQW4_stub(void) {
        NotImplemented_nid_no_patch("unknown_iCq5xW5KQW4_stub");
        return 0;
    }

    APS5_EXPORT("Jj4mkpFO2gE", unknown_Jj4mkpFO2gE_stub);
    int APS5_VABI unknown_Jj4mkpFO2gE_stub(void) {
        NotImplemented_nid_no_patch("unknown_Jj4mkpFO2gE_stub");
        return 0;
    }

    APS5_EXPORT("PYFS1H70bDs", unknown_PYFS1H70bDs_stub);
    int APS5_VABI unknown_PYFS1H70bDs_stub(void) {
        NotImplemented_nid_no_patch("unknown_PYFS1H70bDs_stub");
        return 0;
    }

    APS5_EXPORT("XTWR0UXvcgs", unknown_XTWR0UXvcgs_stub);
    int APS5_VABI unknown_XTWR0UXvcgs_stub(void) {
        NotImplemented_nid_no_patch("unknown_XTWR0UXvcgs_stub");
        return 0;
    }

    APS5_EXPORT("31Bh5lfPPXs", unknown_31Bh5lfPPXs_stub);
    int APS5_VABI unknown_31Bh5lfPPXs_stub(void) {
        NotImplemented_nid_no_patch("unknown_31Bh5lfPPXs_stub");
        return 0;
    }

    APS5_EXPORT("Kv8XXD7X7XQ", unknown_Kv8XXD7X7XQ_stub);
    int APS5_VABI unknown_Kv8XXD7X7XQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_Kv8XXD7X7XQ_stub");
        return 0;
    }

    APS5_EXPORT("o2PhQ4mUZuE", unknown_o2PhQ4mUZuE_stub);
    int APS5_VABI unknown_o2PhQ4mUZuE_stub(void) {
        NotImplemented_nid_no_patch("unknown_o2PhQ4mUZuE_stub");
        return 0;
    }

    APS5_EXPORT("6esKXS17kNM", unknown_6esKXS17kNM_stub);
    int APS5_VABI unknown_6esKXS17kNM_stub(void) {
        NotImplemented_nid_no_patch("unknown_6esKXS17kNM_stub");
        return 0;
    }

    APS5_EXPORT("YlpnKm99h3Q", unknown_YlpnKm99h3Q_stub);
    int APS5_VABI unknown_YlpnKm99h3Q_stub(void) {
        NotImplemented_nid_no_patch("unknown_YlpnKm99h3Q_stub");
        return 0;
    }

    APS5_EXPORT("q-uIM1VNvwg", unknown_q_uIM1VNvwg_stub);
    int APS5_VABI unknown_q_uIM1VNvwg_stub(void) {
        NotImplemented_nid_no_patch("unknown_q_uIM1VNvwg_stub");
        return 0;
    }

    APS5_EXPORT("CQtPRSF6Ds8", unknown_CQtPRSF6Ds8_stub);
    int APS5_VABI unknown_CQtPRSF6Ds8_stub(void) {
        NotImplemented_nid_no_patch("unknown_CQtPRSF6Ds8_stub");
        return 0;
    }

    APS5_EXPORT("rdgs5Z1MyFw", unknown_rdgs5Z1MyFw_stub);
    int APS5_VABI unknown_rdgs5Z1MyFw_stub(void) {
        NotImplemented_nid_no_patch("unknown_rdgs5Z1MyFw_stub");
        return 0;
    }

    APS5_EXPORT("KjNeZ-29ysQ", unknown_KjNeZ_29ysQ_stub);
    int APS5_VABI unknown_KjNeZ_29ysQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_KjNeZ_29ysQ_stub");
        return 0;
    }

    APS5_EXPORT("XUjdsSTTZ3U", unknown_XUjdsSTTZ3U_stub);
    int APS5_VABI unknown_XUjdsSTTZ3U_stub(void) {
        NotImplemented_nid_no_patch("unknown_XUjdsSTTZ3U_stub");
        return 0;
    }

    APS5_EXPORT("noQgleu+KLE", unknown_noQgleu_KLE_stub);
    int APS5_VABI unknown_noQgleu_KLE_stub(void) {
        NotImplemented_nid_no_patch("unknown_noQgleu_KLE_stub");
        return 0;
    }

    APS5_EXPORT("XbkjbobZlCY", unknown_XbkjbobZlCY_stub);
    int APS5_VABI unknown_XbkjbobZlCY_stub(int* context, const void* commId, const void* param, int flags) {
        (void)commId;
        (void)param;
        (void)flags;
        if (context) *context = 1; // Default valid trophy context
        return 0; // SCE_OK
    }

    APS5_EXPORT("q7U6tEAQf7c", unknown_q7U6tEAQf7c_stub);
    int APS5_VABI unknown_q7U6tEAQf7c_stub(int* handle) {
        if (handle) *handle = 1; // Default valid trophy handle
        return 0; // SCE_OK
    }

    APS5_EXPORT("TJCAxto9SEU", unknown_TJCAxto9SEU_stub);
    int APS5_VABI unknown_TJCAxto9SEU_stub(int context, int handle, uint64_t options) {
        (void)context;
        (void)handle;
        (void)options;
        return 0; // SCE_OK
    }

    APS5_EXPORT("GNcF4oidY0Y", unknown_GNcF4oidY0Y_stub);
    int APS5_VABI unknown_GNcF4oidY0Y_stub(int handle) {
        (void)handle;
        return 0; // SCE_OK
    }

    APS5_EXPORT("28xmRUFao68", unknown_28xmRUFao68_stub);
    int APS5_VABI unknown_28xmRUFao68_stub(int context, int handle, int trophyId, void* platinumId) {
        (void)context;
        (void)handle;
        (void)trophyId;
        (void)platinumId;
        return 0; // SCE_OK
    }

    APS5_EXPORT("LHuSmO3SLd8", unknown_LHuSmO3SLd8_stub);
    int APS5_VABI unknown_LHuSmO3SLd8_stub(int context, int handle, void* flags, void* count) {
        (void)context;
        (void)handle;
        (void)flags;
        (void)count;
        return 0; // SCE_OK
    }

    APS5_EXPORT("zuftnZ9BD9w", unknown_zuftnZ9BD9w_stub);
    int APS5_VABI unknown_zuftnZ9BD9w_stub(void) {
        NotImplemented_nid_no_patch("unknown_zuftnZ9BD9w_stub");
        return 0;
    }

    APS5_EXPORT("6ClJwE3AiGs", unknown_6ClJwE3AiGs_stub);
    int APS5_VABI unknown_6ClJwE3AiGs_stub(void) {
        NotImplemented_nid_no_patch("unknown_6ClJwE3AiGs_stub");
        return 0;
    }

    APS5_EXPORT("7ONbnvN2brw", unknown_7ONbnvN2brw_stub);
    int APS5_VABI unknown_7ONbnvN2brw_stub(void) {
        NotImplemented_nid_no_patch("unknown_7ONbnvN2brw_stub");
        return 0;
    }

    APS5_EXPORT("XaKJqdhjD88", unknown_XaKJqdhjD88_stub);
    int APS5_VABI unknown_XaKJqdhjD88_stub(void) {
        NotImplemented_nid_no_patch("unknown_XaKJqdhjD88_stub");
        return 0;
    }

    APS5_EXPORT("+9j+VbOE+xQ", unknown__9j_VbOE_xQ_stub);
    int APS5_VABI unknown__9j_VbOE_xQ_stub(void) {
        NotImplemented_nid_no_patch("unknown__9j_VbOE_xQ_stub");
        return 0;
    }

    APS5_EXPORT("NhyOMK5FxAk", unknown_NhyOMK5FxAk_stub);
    int APS5_VABI unknown_NhyOMK5FxAk_stub(void) {
        NotImplemented_nid_no_patch("unknown_NhyOMK5FxAk_stub");
        return 0;
    }

    APS5_EXPORT("Foc0YVGG9s8", unknown_Foc0YVGG9s8_stub);
    int APS5_VABI unknown_Foc0YVGG9s8_stub(void) {
        NotImplemented_nid_no_patch("unknown_Foc0YVGG9s8_stub");
        return 0;
    }

    APS5_EXPORT("6ZKsmn9DS0Y", unknown_6ZKsmn9DS0Y_stub);
    int APS5_VABI unknown_6ZKsmn9DS0Y_stub(void) {
        NotImplemented_nid_no_patch("unknown_6ZKsmn9DS0Y_stub");
        return 0;
    }

    APS5_EXPORT("ZpzDxqY5Zcw", unknown_ZpzDxqY5Zcw_stub);
    int APS5_VABI unknown_ZpzDxqY5Zcw_stub(void) {
        NotImplemented_nid_no_patch("unknown_ZpzDxqY5Zcw_stub");
        return 0;
    }

    APS5_EXPORT("qc4pnagDrkQ", unknown_qc4pnagDrkQ_stub);
    int APS5_VABI unknown_qc4pnagDrkQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_qc4pnagDrkQ_stub");
        return 0;
    }

    APS5_EXPORT("iJEDK60-2p4", unknown_iJEDK60_2p4_stub);
    int APS5_VABI unknown_iJEDK60_2p4_stub(void) {
        NotImplemented_nid_no_patch("unknown_iJEDK60_2p4_stub");
        return 0;
    }

    APS5_EXPORT("cBzNNtt2-GU", unknown_cBzNNtt2_GU_stub);
    int APS5_VABI unknown_cBzNNtt2_GU_stub(void) {
        NotImplemented_nid_no_patch("unknown_cBzNNtt2_GU_stub");
        return 0;
    }

    APS5_EXPORT("gpSEllb2338", unknown_gpSEllb2338_stub);
    int APS5_VABI unknown_gpSEllb2338_stub(void) {
        NotImplemented_nid_no_patch("unknown_gpSEllb2338_stub");
        return 0;
    }

    APS5_EXPORT("evQPB2JiOTo", unknown_evQPB2JiOTo_stub);
    int APS5_VABI unknown_evQPB2JiOTo_stub(void) {
        NotImplemented_nid_no_patch("unknown_evQPB2JiOTo_stub");
        return 0;
    }

    APS5_EXPORT("i51FQZY--Sw", unknown_i51FQZY__Sw_stub);
    int APS5_VABI unknown_i51FQZY__Sw_stub(void) {
        NotImplemented_nid_no_patch("unknown_i51FQZY__Sw_stub");
        return 0;
    }

    APS5_EXPORT("jmiUcZi+ONI", unknown_jmiUcZi_ONI_stub);
    int APS5_VABI unknown_jmiUcZi_ONI_stub(void) {
        NotImplemented_nid_no_patch("unknown_jmiUcZi_ONI_stub");
        return 0;
    }

    APS5_EXPORT("3uIwm8ckbVc", unknown_3uIwm8ckbVc_stub);
    int APS5_VABI unknown_3uIwm8ckbVc_stub(void) {
        NotImplemented_nid_no_patch("unknown_3uIwm8ckbVc_stub");
        return 0;
    }

    APS5_EXPORT("mXJwKDDXQ3s", unknown_mXJwKDDXQ3s_stub);
    int APS5_VABI unknown_mXJwKDDXQ3s_stub(void) {
        NotImplemented_nid_no_patch("unknown_mXJwKDDXQ3s_stub");
        return 0;
    }

    APS5_EXPORT("F8luFJ2FEPY", unknown_F8luFJ2FEPY_stub);
    int APS5_VABI unknown_F8luFJ2FEPY_stub(void) {
        NotImplemented_nid_no_patch("unknown_F8luFJ2FEPY_stub");
        return 0;
    }

    APS5_EXPORT("IGc6FTBp6jE", unknown_IGc6FTBp6jE_stub);
    int APS5_VABI unknown_IGc6FTBp6jE_stub(void) {
        NotImplemented_nid_no_patch("unknown_IGc6FTBp6jE_stub");
        return 0;
    }

    APS5_EXPORT("9IKooW79-AM", unknown_9IKooW79_AM_stub);
    int APS5_VABI unknown_9IKooW79_AM_stub(void) {
        NotImplemented_nid_no_patch("unknown_9IKooW79_AM_stub");
        return 0;
    }

    APS5_EXPORT("usKbuvy2hQg", unknown_usKbuvy2hQg_stub);
    int APS5_VABI unknown_usKbuvy2hQg_stub(void) {
        NotImplemented_nid_no_patch("unknown_usKbuvy2hQg_stub");
        return 0;
    }

    APS5_EXPORT("b0xyllnVY-I", unknown_b0xyllnVY_I_stub);
    int APS5_VABI unknown_b0xyllnVY_I_stub(void) {
        NotImplemented_nid_no_patch("unknown_b0xyllnVY_I_stub");
        return 0;
    }

    APS5_EXPORT("Kx-h-nWQJ8A", unknown_Kx_h_nWQJ8A_stub);
    int APS5_VABI unknown_Kx_h_nWQJ8A_stub(void) {
        NotImplemented_nid_no_patch("unknown_Kx_h_nWQJ8A_stub");
        return 0;
    }

    APS5_EXPORT("b08AgtPlHPg", unknown_b08AgtPlHPg_stub);
    int APS5_VABI unknown_b08AgtPlHPg_stub(void) {
        NotImplemented_nid_no_patch("unknown_b08AgtPlHPg_stub");
        return 0;
    }

    APS5_EXPORT("ihxrbsoSKWc", unknown_ihxrbsoSKWc_stub);
    int APS5_VABI unknown_ihxrbsoSKWc_stub(void) {
        NotImplemented_nid_no_patch("unknown_ihxrbsoSKWc_stub");
        return 0;
    }

    APS5_EXPORT("X9Omw9dwv5M", unknown_X9Omw9dwv5M_stub);
    int APS5_VABI unknown_X9Omw9dwv5M_stub(void) {
        NotImplemented_nid_no_patch("unknown_X9Omw9dwv5M_stub");
        return 0;
    }

    APS5_EXPORT("ffrNQOshows", unknown_ffrNQOshows_stub);
    int APS5_VABI unknown_ffrNQOshows_stub(void) {
        NotImplemented_nid_no_patch("unknown_ffrNQOshows_stub");
        return 0;
    }

    APS5_EXPORT("EJapNl2+pgU", unknown_EJapNl2_pgU_stub);
    int APS5_VABI unknown_EJapNl2_pgU_stub(void) {
        NotImplemented_nid_no_patch("unknown_EJapNl2_pgU_stub");
        return 0;
    }

    APS5_EXPORT("5udAm+6boVg", unknown_5udAm_6boVg_stub);
    int APS5_VABI unknown_5udAm_6boVg_stub(void) {
        NotImplemented_nid_no_patch("unknown_5udAm_6boVg_stub");
        return 0;
    }

    APS5_EXPORT("qpGITzPE+Zc", unknown_qpGITzPE_Zc_stub);
    int APS5_VABI unknown_qpGITzPE_Zc_stub(void) {
        NotImplemented_nid_no_patch("unknown_qpGITzPE_Zc_stub");
        return 0;
    }

    APS5_EXPORT("+AFvOEXrKJk", unknown__AFvOEXrKJk_stub);
    int APS5_VABI unknown__AFvOEXrKJk_stub(void) {
        NotImplemented_nid_no_patch("unknown__AFvOEXrKJk_stub");
        return 0;
    }

    APS5_EXPORT("FUHG8sQ3R58", unknown_FUHG8sQ3R58_stub);
    int APS5_VABI unknown_FUHG8sQ3R58_stub(void) {
        NotImplemented_nid_no_patch("unknown_FUHG8sQ3R58_stub");
        return 0;
    }

    APS5_EXPORT("jtkqXpAOY6w", unknown_jtkqXpAOY6w_stub);
    int APS5_VABI unknown_jtkqXpAOY6w_stub(void) {
        NotImplemented_nid_no_patch("unknown_jtkqXpAOY6w_stub");
        return 0;
    }

    APS5_EXPORT("VJNjFtqiF5w", unknown_VJNjFtqiF5w_stub);
    int APS5_VABI unknown_VJNjFtqiF5w_stub(void) {
        NotImplemented_nid_no_patch("unknown_VJNjFtqiF5w_stub");
        return 0;
    }

    APS5_EXPORT("vckdzbQ46SI", unknown_vckdzbQ46SI_stub);
    int APS5_VABI unknown_vckdzbQ46SI_stub(void) {
        NotImplemented_nid_no_patch("unknown_vckdzbQ46SI_stub");
        return 0;
    }

    APS5_EXPORT("5uFKckiJYRM", unknown_5uFKckiJYRM_stub);
    int APS5_VABI unknown_5uFKckiJYRM_stub(void) {
        NotImplemented_nid_no_patch("unknown_5uFKckiJYRM_stub");
        return 0;
    }

    APS5_EXPORT("q-qhDxP67Hg", unknown_q_qhDxP67Hg_stub);
    int APS5_VABI unknown_q_qhDxP67Hg_stub(void) {
        NotImplemented_nid_no_patch("unknown_q_qhDxP67Hg_stub");
        return 0;
    }

    APS5_EXPORT("K3BKBBYKUSE", unknown_K3BKBBYKUSE_stub);
    int APS5_VABI unknown_K3BKBBYKUSE_stub(void) {
        NotImplemented_nid_no_patch("unknown_K3BKBBYKUSE_stub");
        return 0;
    }

    APS5_EXPORT("cFCp0NX8wf0", unknown_cFCp0NX8wf0_stub);
    int APS5_VABI unknown_cFCp0NX8wf0_stub(void) {
        NotImplemented_nid_no_patch("unknown_cFCp0NX8wf0_stub");
        return 0;
    }

    APS5_EXPORT("gAhCn6UiU4Y", unknown_gAhCn6UiU4Y_stub);
    int APS5_VABI unknown_gAhCn6UiU4Y_stub(void* dcbAddr, void* vsShaderPtr, uint32_t shaderModifier, bool isOffchip, void* fetchShader, uint32_t offsetInDwords) {
        // sceGnmSetVsShader - forward to libSceGnm implementation
#ifdef _WIN32
        using Fn = int (APS5_VABI *)(void*, void*, uint32_t, bool, void*, uint32_t);
        static Fn s_fn = nullptr;
        static bool s_init = false;
        if (!s_init) {
            s_init = true;
            HMODULE h = GetModuleHandleW(L"libSceGnm.prx");
            if (!h) h = LoadLibraryW(L"libs/libSceGnm.prx");
            if (!h) h = LoadLibraryW(L"libSceGnm.prx");
            if (h) s_fn = reinterpret_cast<Fn>(GetProcAddress(h, "gAhCn6UiU4Y"));
        }
        if (s_fn) return s_fn(dcbAddr, vsShaderPtr, shaderModifier, isOffchip, fetchShader, offsetInDwords);
#endif
        return 0;
    }

    APS5_EXPORT("XiyzNZ9J4nQ", unknown_XiyzNZ9J4nQ_stub);
    int APS5_VABI unknown_XiyzNZ9J4nQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_XiyzNZ9J4nQ_stub");
        return 0;
    }

    APS5_EXPORT("+xuDhxlWRPg", unknown__xuDhxlWRPg_stub);
    int APS5_VABI unknown__xuDhxlWRPg_stub(void) {
        NotImplemented_nid_no_patch("unknown__xuDhxlWRPg_stub");
        return 0;
    }

    APS5_EXPORT("zwY0YV91TTI", unknown_zwY0YV91TTI_stub);
    int APS5_VABI unknown_zwY0YV91TTI_stub(void) {
        NotImplemented_nid_no_patch("unknown_zwY0YV91TTI_stub");
        return 0;
    }

    APS5_EXPORT("xbxNatawohc", unknown_xbxNatawohc_stub);
    int APS5_VABI unknown_xbxNatawohc_stub(
        uint32_t count,
        uint32_t* dcb_gpu_addrs[],
        uint32_t* dcb_sizes_in_bytes,
        uint32_t* ccb_gpu_addrs[],
        uint32_t* ccb_sizes_in_bytes,
        uint32_t vo_handle,
        uint32_t buf_idx,
        uint32_t flip_mode,
        int64_t flip_arg
    ) {
        static int flip_counter = 0;
        if (flip_counter < 10 || (flip_counter % 300) == 0) {
            std::printf("[AnyPS4 GNM] sceGnmSubmitAndFlipCommandBuffers: count=%u, handle=%u, buf_idx=%u, mode=%u, flip_arg=%lld (flip #%d)\n",
                        count, vo_handle, buf_idx, flip_mode, (long long)flip_arg, flip_counter);
            std::fflush(stdout);
        }
        flip_counter++;

#ifdef _WIN32
        using SceVideoOutSubmitFlipFn = int (APS5_VABI *)(int handle, int index, int flipMode, int64_t flipArg);
        static SceVideoOutSubmitFlipFn s_submitFlip = nullptr;
        static bool s_resolved = false;
        if (!s_resolved) {
            s_resolved = true;
            HMODULE h = GetModuleHandleW(L"libSceVideoOut.prx");
            if (!h) h = LoadLibraryW(L"libs/libSceVideoOut.prx");
            if (!h) h = LoadLibraryW(L"libSceVideoOut.prx");
            if (h) {
                s_submitFlip = reinterpret_cast<SceVideoOutSubmitFlipFn>(
                    reinterpret_cast<void*>(GetProcAddress(h, "U46NwOiJpys"))
                );
                if (!s_submitFlip) {
                    s_submitFlip = reinterpret_cast<SceVideoOutSubmitFlipFn>(
                        reinterpret_cast<void*>(GetProcAddress(h, "sceVideoOutSubmitFlip"))
                    );
                }
            }
            std::printf("[AnyPS4 GNM] Resolved sceVideoOutSubmitFlip = %p\n", (void*)s_submitFlip);
            std::fflush(stdout);
        }
        if (s_submitFlip) {
            try {
                return s_submitFlip(static_cast<int>(vo_handle), static_cast<int>(buf_idx), static_cast<int>(flip_mode), flip_arg);
            } catch (const std::exception& e) {
                static bool logged_ex = false;
                if (!logged_ex) {
                    logged_ex = true;
                    std::printf("[AnyPS4 GNM] sceVideoOutSubmitFlip threw: %s (suppressing further)\n", e.what());
                    std::fflush(stdout);
                }
                return 0;
            }
        }
#endif
        return 0;
    }

    APS5_EXPORT("Ga6r7H6Y0RI", unknown_Ga6r7H6Y0RI_stub);
    int APS5_VABI unknown_Ga6r7H6Y0RI_stub(void) {
        NotImplemented_nid_no_patch("unknown_Ga6r7H6Y0RI_stub");
        return 0;
    }

    APS5_EXPORT("jRcI8VcgTz4", unknown_jRcI8VcgTz4_stub);
    int APS5_VABI unknown_jRcI8VcgTz4_stub(void) {
        NotImplemented_nid_no_patch("unknown_jRcI8VcgTz4_stub");
        return 0;
    }

    APS5_EXPORT("yvZ73uQUqrk", unknown_yvZ73uQUqrk_stub);
    int APS5_VABI unknown_yvZ73uQUqrk_stub(void) {
        // sceGnmSubmitDone
        return 0;
    }

    APS5_EXPORT("UJwNuMBcUAk", unknown_UJwNuMBcUAk_stub);
    int APS5_VABI unknown_UJwNuMBcUAk_stub(void) {
        NotImplemented_nid_no_patch("unknown_UJwNuMBcUAk_stub");
        return 0;
    }

    APS5_EXPORT("PVT+fuoS9gU", unknown_PVT_fuoS9gU_stub);
    int APS5_VABI unknown_PVT_fuoS9gU_stub(void) {
        NotImplemented_nid_no_patch("unknown_PVT_fuoS9gU_stub");
        return 0;
    }

    APS5_EXPORT("ArSg-TGinhk", unknown_ArSg_TGinhk_stub);
    int APS5_VABI unknown_ArSg_TGinhk_stub(void) {
        NotImplemented_nid_no_patch("unknown_ArSg_TGinhk_stub");
        return 0;
    }

    APS5_EXPORT("UtObDRQiGbs", unknown_UtObDRQiGbs_stub);
    int APS5_VABI unknown_UtObDRQiGbs_stub(void) {
        NotImplemented_nid_no_patch("unknown_UtObDRQiGbs_stub");
        return 0;
    }

    APS5_EXPORT("bX5IbRvECXk", unknown_bX5IbRvECXk_stub);
    int APS5_VABI unknown_bX5IbRvECXk_stub(void) {
        NotImplemented_nid_no_patch("unknown_bX5IbRvECXk_stub");
        return 0;
    }

    APS5_EXPORT("byXlqupd8cE", unknown_byXlqupd8cE_stub);
    int APS5_VABI unknown_byXlqupd8cE_stub(void) {
        NotImplemented_nid_no_patch("unknown_byXlqupd8cE_stub");
        return 0;
    }

    APS5_EXPORT("HHo1BAljZO8", unknown_HHo1BAljZO8_stub);
    int APS5_VABI unknown_HHo1BAljZO8_stub(void) {
        NotImplemented_nid_no_patch("unknown_HHo1BAljZO8_stub");
        return 0;
    }

    APS5_EXPORT("0BzLGljcwBo", unknown_0BzLGljcwBo_stub);
    int APS5_VABI unknown_0BzLGljcwBo_stub(void) {
        NotImplemented_nid_no_patch("unknown_0BzLGljcwBo_stub");
        return 0;
    }

    APS5_EXPORT("Z43vKp5k7r0", unknown_Z43vKp5k7r0_stub);
    int APS5_VABI unknown_Z43vKp5k7r0_stub(void) {
        NotImplemented_nid_no_patch("unknown_Z43vKp5k7r0_stub");
        return 0;
    }

    APS5_EXPORT("wED4ZXCFJT0", unknown_wED4ZXCFJT0_stub);
    int APS5_VABI unknown_wED4ZXCFJT0_stub(void) {
        NotImplemented_nid_no_patch("unknown_wED4ZXCFJT0_stub");
        return 0;
    }

    APS5_EXPORT("nF6bFRUBRAU", unknown_nF6bFRUBRAU_stub);
    int APS5_VABI unknown_nF6bFRUBRAU_stub(void) {
        NotImplemented_nid_no_patch("unknown_nF6bFRUBRAU_stub");
        return 0;
    }

    APS5_EXPORT("HlTPoZ-oY7Y", unknown_HlTPoZ_oY7Y_stub);
    int APS5_VABI unknown_HlTPoZ_oY7Y_stub(void) {
        NotImplemented_nid_no_patch("unknown_HlTPoZ_oY7Y_stub");
        return 0;
    }

    APS5_EXPORT("GGsn7jMTxw4", unknown_GGsn7jMTxw4_stub);
    int APS5_VABI unknown_GGsn7jMTxw4_stub(void) {
        NotImplemented_nid_no_patch("unknown_GGsn7jMTxw4_stub");
        return 0;
    }

    APS5_EXPORT("ED9-Fjr8Ta4", unknown_ED9_Fjr8Ta4_stub);
    int APS5_VABI unknown_ED9_Fjr8Ta4_stub(void) {
        NotImplemented_nid_no_patch("unknown_ED9_Fjr8Ta4_stub");
        return 0;
    }

    APS5_EXPORT("thbPcG7E7qk", unknown_thbPcG7E7qk_stub);
    int APS5_VABI unknown_thbPcG7E7qk_stub(void) {
        NotImplemented_nid_no_patch("unknown_thbPcG7E7qk_stub");
        return 0;
    }

    APS5_EXPORT("jHdPvIzlpKc", unknown_jHdPvIzlpKc_stub);
    int APS5_VABI unknown_jHdPvIzlpKc_stub(void) {
        NotImplemented_nid_no_patch("unknown_jHdPvIzlpKc_stub");
        return 0;
    }

    APS5_EXPORT("oYM+YzfCm2Y", unknown_oYM_YzfCm2Y_stub);
    int APS5_VABI unknown_oYM_YzfCm2Y_stub(void) {
        NotImplemented_nid_no_patch("unknown_oYM_YzfCm2Y_stub");
        return 0;
    }

    APS5_EXPORT("4v+otIIdjqg", unknown_4v_otIIdjqg_stub);
    int APS5_VABI unknown_4v_otIIdjqg_stub(void) {
        NotImplemented_nid_no_patch("unknown_4v_otIIdjqg_stub");
        return 0;
    }

    APS5_EXPORT("cUCo8OvArrw", unknown_cUCo8OvArrw_stub);
    int APS5_VABI unknown_cUCo8OvArrw_stub(void) {
        NotImplemented_nid_no_patch("unknown_cUCo8OvArrw_stub");
        return 0;
    }

    APS5_EXPORT("yb2cRhagD1I", unknown_yb2cRhagD1I_stub);
    // NID yb2cRhagD1I = sceGnmDrawInitDefaultHardwareState350.
    // Signature: uint32_t sceGnmDrawInitDefaultHardwareState350(uint32_t* cmdbuf, uint32_t sizeInDwords)
    // Returns dwords written so the caller advances its write pointer.
    // Minimal implementation: write PM4 NOPs and return the packet size.
    uint32_t APS5_VABI unknown_yb2cRhagD1I_stub(uint32_t* cmdbuf, uint32_t sizeInDwords) {
        static constexpr uint32_t kInitSize = 0xFEu;
        if (!cmdbuf || sizeInDwords < kInitSize) return 0;
        // Fill with PM4 type-3 NOP packets so the buffer contains valid data.
        cmdbuf[0] = 0xC0000000u | (0x10u << 8) | ((kInitSize - 2) & 0xFFu);
        for (uint32_t i = 1; i < kInitSize; ++i) cmdbuf[i] = 0;
        return kInitSize;
    }

    APS5_EXPORT("im2ZuItabu4", unknown_im2ZuItabu4_stub);
    int APS5_VABI unknown_im2ZuItabu4_stub(void) {
        NotImplemented_nid_no_patch("unknown_im2ZuItabu4_stub");
        return 0;
    }

    APS5_EXPORT("stDSYW2SBVM", unknown_stDSYW2SBVM_stub);
    int APS5_VABI unknown_stDSYW2SBVM_stub(void) {
        NotImplemented_nid_no_patch("unknown_stDSYW2SBVM_stub");
        return 0;
    }

    APS5_EXPORT("TLV4mswiZ4A", unknown_TLV4mswiZ4A_stub);
    int APS5_VABI unknown_TLV4mswiZ4A_stub(void) {
        NotImplemented_nid_no_patch("unknown_TLV4mswiZ4A_stub");
        return 0;
    }

    APS5_EXPORT("yhFCnaz5daw", unknown_yhFCnaz5daw_stub);
    int APS5_VABI unknown_yhFCnaz5daw_stub(void) {
        NotImplemented_nid_no_patch("unknown_yhFCnaz5daw_stub");
        return 0;
    }

    APS5_EXPORT("fhKwCVVj9nk", unknown_fhKwCVVj9nk_stub);
    int APS5_VABI unknown_fhKwCVVj9nk_stub(void) {
        NotImplemented_nid_no_patch("unknown_fhKwCVVj9nk_stub");
        return 0;
    }

    APS5_EXPORT("k8EXkhIP+lM", unknown_k8EXkhIP_lM_stub);
    int APS5_VABI unknown_k8EXkhIP_lM_stub(void) {
        NotImplemented_nid_no_patch("unknown_k8EXkhIP_lM_stub");
        return 0;
    }

    APS5_EXPORT("nLM2i2+65hA", unknown_nLM2i2_65hA_stub);
    int APS5_VABI unknown_nLM2i2_65hA_stub(void) {
        NotImplemented_nid_no_patch("unknown_nLM2i2_65hA_stub");
        return 0;
    }

    APS5_EXPORT("GNlx+y7xPdE", unknown_GNlx_y7xPdE_stub);
    int APS5_VABI unknown_GNlx_y7xPdE_stub(void) {
        NotImplemented_nid_no_patch("unknown_GNlx_y7xPdE_stub");
        return 0;
    }

    APS5_EXPORT("mLVL7N7BVBg", unknown_mLVL7N7BVBg_stub);
    int APS5_VABI unknown_mLVL7N7BVBg_stub(void) {
        NotImplemented_nid_no_patch("unknown_mLVL7N7BVBg_stub");
        return 0;
    }

    APS5_EXPORT("V31V01UiScY", unknown_V31V01UiScY_stub);
    int APS5_VABI unknown_V31V01UiScY_stub(void) {
        NotImplemented_nid_no_patch("unknown_V31V01UiScY_stub");
        return 0;
    }

    APS5_EXPORT("R6z1xM3pW-w", unknown_R6z1xM3pW_w_stub);
    int APS5_VABI unknown_R6z1xM3pW_w_stub(void) {
        NotImplemented_nid_no_patch("unknown_R6z1xM3pW_w_stub");
        return 0;
    }

    APS5_EXPORT("d88anrgNoKY", unknown_d88anrgNoKY_stub);
    int APS5_VABI unknown_d88anrgNoKY_stub(void) {
        NotImplemented_nid_no_patch("unknown_d88anrgNoKY_stub");
        return 0;
    }

    APS5_EXPORT("Fa3x75OOLRA", unknown_Fa3x75OOLRA_stub);
    int APS5_VABI unknown_Fa3x75OOLRA_stub(void) {
        NotImplemented_nid_no_patch("unknown_Fa3x75OOLRA_stub");
        return 0;
    }

    APS5_EXPORT("4Mv9OXypBG8", unknown_4Mv9OXypBG8_stub);
    int APS5_VABI unknown_4Mv9OXypBG8_stub(void) {
        NotImplemented_nid_no_patch("unknown_4Mv9OXypBG8_stub");
        return 0;
    }

    APS5_EXPORT("iBt3Oe00Kvc", unknown_iBt3Oe00Kvc_stub);
    int APS5_VABI unknown_iBt3Oe00Kvc_stub(void) {
        NotImplemented_nid_no_patch("unknown_iBt3Oe00Kvc_stub");
        return 0;
    }

    APS5_EXPORT("SXw4dZEkgpA", unknown_SXw4dZEkgpA_stub);
    int APS5_VABI unknown_SXw4dZEkgpA_stub(void) {
        NotImplemented_nid_no_patch("unknown_SXw4dZEkgpA_stub");
        return 0;
    }

    APS5_EXPORT("BgM3t3LvcNk", unknown_BgM3t3LvcNk_stub);
    int APS5_VABI unknown_BgM3t3LvcNk_stub(void) {
        NotImplemented_nid_no_patch("unknown_BgM3t3LvcNk_stub");
        return 0;
    }

    APS5_EXPORT("qGP74T5OWJc", unknown_qGP74T5OWJc_stub);
    int APS5_VABI unknown_qGP74T5OWJc_stub(void) {
        NotImplemented_nid_no_patch("unknown_qGP74T5OWJc_stub");
        return 0;
    }

    APS5_EXPORT("hsZPf1lON7E", unknown_hsZPf1lON7E_stub);
    int APS5_VABI unknown_hsZPf1lON7E_stub(void) {
        NotImplemented_nid_no_patch("unknown_hsZPf1lON7E_stub");
        return 0;
    }

    APS5_EXPORT("RX7XCNSaL6I", unknown_RX7XCNSaL6I_stub);
    int APS5_VABI unknown_RX7XCNSaL6I_stub(void) {
        NotImplemented_nid_no_patch("unknown_RX7XCNSaL6I_stub");
        return 0;
    }

    APS5_EXPORT("UoYY0DWMC0U", unknown_UoYY0DWMC0U_stub);
    int APS5_VABI unknown_UoYY0DWMC0U_stub(void) {
        NotImplemented_nid_no_patch("unknown_UoYY0DWMC0U_stub");
        return 0;
    }

    APS5_EXPORT("H7-fgvEutM0", unknown_H7_fgvEutM0_stub);
    int APS5_VABI unknown_H7_fgvEutM0_stub(void) {
        NotImplemented_nid_no_patch("unknown_H7_fgvEutM0_stub");
        return 0;
    }

    APS5_EXPORT("oL4hGI1PMpw", unknown_oL4hGI1PMpw_stub);
    int APS5_VABI unknown_oL4hGI1PMpw_stub(void) {
        NotImplemented_nid_no_patch("unknown_oL4hGI1PMpw_stub");
        return 0;
    }

    APS5_EXPORT("Fwvh++m9IQI", unknown_Fwvh__m9IQI_stub);
    int APS5_VABI unknown_Fwvh__m9IQI_stub(void) {
        NotImplemented_nid_no_patch("unknown_Fwvh__m9IQI_stub");
        return 0;
    }

    APS5_EXPORT("tZCSL5ulnB4", unknown_tZCSL5ulnB4_stub);
    int APS5_VABI unknown_tZCSL5ulnB4_stub(void) {
        NotImplemented_nid_no_patch("unknown_tZCSL5ulnB4_stub");
        return 0;
    }

    APS5_EXPORT("iFirFzgYsvw", unknown_iFirFzgYsvw_stub);
    int APS5_VABI unknown_iFirFzgYsvw_stub(void) {
        NotImplemented_nid_no_patch("unknown_iFirFzgYsvw_stub");
        return 0;
    }

    APS5_EXPORT("KnldROUkWJY", unknown_KnldROUkWJY_stub);
    int APS5_VABI unknown_KnldROUkWJY_stub(void) {
        NotImplemented_nid_no_patch("unknown_KnldROUkWJY_stub");
        return 0;
    }

    APS5_EXPORT("FFVZcCu3zWU", unknown_FFVZcCu3zWU_stub);
    int APS5_VABI unknown_FFVZcCu3zWU_stub(void) {
        NotImplemented_nid_no_patch("unknown_FFVZcCu3zWU_stub");
        return 0;
    }

    APS5_EXPORT("QJjPjlmPAL0", unknown_QJjPjlmPAL0_stub);
    int APS5_VABI unknown_QJjPjlmPAL0_stub(void) {
        NotImplemented_nid_no_patch("unknown_QJjPjlmPAL0_stub");
        return 0;
    }

    APS5_EXPORT("dewXw5roLs0", unknown_dewXw5roLs0_stub);
    int APS5_VABI unknown_dewXw5roLs0_stub(void) {
        NotImplemented_nid_no_patch("unknown_dewXw5roLs0_stub");
        return 0;
    }

    APS5_EXPORT("fzJdEihTFV4", unknown_fzJdEihTFV4_stub);
    int APS5_VABI unknown_fzJdEihTFV4_stub(void) {
        NotImplemented_nid_no_patch("unknown_fzJdEihTFV4_stub");
        return 0;
    }

    APS5_EXPORT("4PKnYXOhcx4", unknown_4PKnYXOhcx4_stub);
    int APS5_VABI unknown_4PKnYXOhcx4_stub(void) {
        NotImplemented_nid_no_patch("unknown_4PKnYXOhcx4_stub");
        return 0;
    }

    APS5_EXPORT("O0S96YnD04U", unknown_O0S96YnD04U_stub);
    int APS5_VABI unknown_O0S96YnD04U_stub(void) {
        NotImplemented_nid_no_patch("unknown_O0S96YnD04U_stub");
        return 0;
    }

    APS5_EXPORT("UBv7FkVfzcQ", unknown_UBv7FkVfzcQ_stub);
    int APS5_VABI unknown_UBv7FkVfzcQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_UBv7FkVfzcQ_stub");
        return 0;
    }

    APS5_EXPORT("bdqdvIkLPIU", unknown_bdqdvIkLPIU_stub);
    int APS5_VABI unknown_bdqdvIkLPIU_stub(void) {
        NotImplemented_nid_no_patch("unknown_bdqdvIkLPIU_stub");
        return 0;
    }

    APS5_EXPORT("UoBuWAhKk7U", unknown_UoBuWAhKk7U_stub);
    int APS5_VABI unknown_UoBuWAhKk7U_stub(void) {
        NotImplemented_nid_no_patch("unknown_UoBuWAhKk7U_stub");
        return 0;
    }

    APS5_EXPORT("nEyFbYUloIM", unknown_nEyFbYUloIM_stub);
    int APS5_VABI unknown_nEyFbYUloIM_stub(void) {
        NotImplemented_nid_no_patch("unknown_nEyFbYUloIM_stub");
        return 0;
    }

    APS5_EXPORT("k7iGTvDQPLQ", unknown_k7iGTvDQPLQ_stub);
    int APS5_VABI unknown_k7iGTvDQPLQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_k7iGTvDQPLQ_stub");
        return 0;
    }

    APS5_EXPORT("ln33zjBrfjk", unknown_ln33zjBrfjk_stub);
    int APS5_VABI unknown_ln33zjBrfjk_stub(void) {
        NotImplemented_nid_no_patch("unknown_ln33zjBrfjk_stub");
        return 0;
    }

    APS5_EXPORT("5SHGNwLXBV4", unknown_5SHGNwLXBV4_stub);
    int APS5_VABI unknown_5SHGNwLXBV4_stub(void) {
        NotImplemented_nid_no_patch("unknown_5SHGNwLXBV4_stub");
        return 0;
    }

    APS5_EXPORT("HzMN7ANqYEc", unknown_HzMN7ANqYEc_stub);
    int APS5_VABI unknown_HzMN7ANqYEc_stub(void) {
        NotImplemented_nid_no_patch("unknown_HzMN7ANqYEc_stub");
        return 0;
    }

    APS5_EXPORT("rTIV11nMQuM", unknown_rTIV11nMQuM_stub);
    int APS5_VABI unknown_rTIV11nMQuM_stub(void) {
        NotImplemented_nid_no_patch("unknown_rTIV11nMQuM_stub");
        return 0;
    }

    APS5_EXPORT("NfvOrNzy6sk", unknown_NfvOrNzy6sk_stub);
    int APS5_VABI unknown_NfvOrNzy6sk_stub(void) {
        NotImplemented_nid_no_patch("unknown_NfvOrNzy6sk_stub");
        return 0;
    }

    APS5_EXPORT("7qZVNgEu+SY", unknown_7qZVNgEu_SY_stub);
    // NID 7qZVNgEu+SY = sceGnmInsertPopMarker (GPU debug marker pop).
    // This is a no-op for a non-debug emulator; return 0 silently.
    int APS5_VABI unknown_7qZVNgEu_SY_stub(void) {
        return 0;
    }

    APS5_EXPORT("aPIZJTXC+cU", unknown_aPIZJTXC_cU_stub);
    int APS5_VABI unknown_aPIZJTXC_cU_stub(void) {
        NotImplemented_nid_no_patch("unknown_aPIZJTXC_cU_stub");
        return 0;
    }

    APS5_EXPORT("W1Etj-jlW7Y", unknown_W1Etj_jlW7Y_stub);
    int APS5_VABI unknown_W1Etj_jlW7Y_stub(void) {
        NotImplemented_nid_no_patch("unknown_W1Etj_jlW7Y_stub");
        return 0;
    }

    APS5_EXPORT("aj3L-iaFmyk", unknown_aj3L_iaFmyk_stub);
    int APS5_VABI unknown_aj3L_iaFmyk_stub(void) {
        NotImplemented_nid_no_patch("unknown_aj3L_iaFmyk_stub");
        return 0;
    }

    APS5_EXPORT("jiItzS6+22g", unknown_jiItzS6_22g_stub);
    int APS5_VABI unknown_jiItzS6_22g_stub(void) {
        NotImplemented_nid_no_patch("unknown_jiItzS6_22g_stub");
        return 0;
    }

    APS5_EXPORT("1qXLHIpROPE", unknown_1qXLHIpROPE_stub);
    int APS5_VABI unknown_1qXLHIpROPE_stub(void) {
        // sceGnmInsertWaitFlipDone
        return 0;
    }

    APS5_EXPORT("MBMa6EFu4Ko", unknown_MBMa6EFu4Ko_stub);
    int APS5_VABI unknown_MBMa6EFu4Ko_stub(void) {
        NotImplemented_nid_no_patch("unknown_MBMa6EFu4Ko_stub");
        return 0;
    }

    APS5_EXPORT("jg33rEKLfVs", unknown_jg33rEKLfVs_stub);
    int APS5_VABI unknown_jg33rEKLfVs_stub(void) {
        // sceGnmIsUserPaEnabled: return 0 (false) so guest title treats performance analysis as disabled
        return 0;
    }

    APS5_EXPORT("26PM5Mzl8zc", unknown_26PM5Mzl8zc_stub);
    int APS5_VABI unknown_26PM5Mzl8zc_stub(void) {
        NotImplemented_nid_no_patch("unknown_26PM5Mzl8zc_stub");
        return 0;
    }

    APS5_EXPORT("RU74kek-N0c", unknown_RU74kek_N0c_stub);
    int APS5_VABI unknown_RU74kek_N0c_stub(void) {
        NotImplemented_nid_no_patch("unknown_RU74kek_N0c_stub");
        return 0;
    }

    APS5_EXPORT("Kl0Z3LH07QI", unknown_Kl0Z3LH07QI_stub);
    int APS5_VABI unknown_Kl0Z3LH07QI_stub(void) {
        NotImplemented_nid_no_patch("unknown_Kl0Z3LH07QI_stub");
        return 0;
    }

    APS5_EXPORT("29oKvKXzEZo", unknown_29oKvKXzEZo_stub);
    int APS5_VABI unknown_29oKvKXzEZo_stub(void) {
        NotImplemented_nid_no_patch("unknown_29oKvKXzEZo_stub");
        return 0;
    }

    APS5_EXPORT("A+uGq+3KFtQ", unknown_A_uGq_3KFtQ_stub);
    int APS5_VABI unknown_A_uGq_3KFtQ_stub(void) {
        NotImplemented_nid_no_patch("unknown_A_uGq_3KFtQ_stub");
        return 0;
    }

    APS5_EXPORT("Q7t4VEYLafI", unknown_Q7t4VEYLafI_stub);
    int APS5_VABI unknown_Q7t4VEYLafI_stub(void) {
        NotImplemented_nid_no_patch("unknown_Q7t4VEYLafI_stub");
        return 0;
    }

    APS5_EXPORT("u9YKpRRHe-M", unknown_u9YKpRRHe_M_stub);
    int APS5_VABI unknown_u9YKpRRHe_M_stub(void) {
        NotImplemented_nid_no_patch("unknown_u9YKpRRHe_M_stub");
        return 0;
    }

    APS5_EXPORT("f33OrruQYbM", unknown_f33OrruQYbM_stub);
    int APS5_VABI unknown_f33OrruQYbM_stub(void) {
        NotImplemented_nid_no_patch("unknown_f33OrruQYbM_stub");
        return 0;
    }

    APS5_EXPORT("6IMbpR7nTzA", unknown_6IMbpR7nTzA_stub);
    int APS5_VABI unknown_6IMbpR7nTzA_stub(void) {
        NotImplemented_nid_no_patch("unknown_6IMbpR7nTzA_stub");
        return 0;
    }

    APS5_EXPORT("9Mv61HaMhfA", unknown_9Mv61HaMhfA_stub);
    int APS5_VABI unknown_9Mv61HaMhfA_stub(void) {
        NotImplemented_nid_no_patch("unknown_9Mv61HaMhfA_stub");
        return 0;
    }

    APS5_EXPORT("ZFqKFl23aMc", unknown_ZFqKFl23aMc_stub);
    int APS5_VABI unknown_ZFqKFl23aMc_stub(void) {
        NotImplemented_nid_no_patch("unknown_ZFqKFl23aMc_stub");
        return 0;
    }

    APS5_EXPORT("nvEwfYAImTs", unknown_nvEwfYAImTs_stub);
    int APS5_VABI unknown_nvEwfYAImTs_stub(void) {
        NotImplemented_nid_no_patch("unknown_nvEwfYAImTs_stub");
        return 0;
    }

    APS5_EXPORT("gObODli-OH8", unknown_gObODli_OH8_stub);
    int APS5_VABI unknown_gObODli_OH8_stub(void) {
        NotImplemented_nid_no_patch("unknown_gObODli_OH8_stub");
        return 0;
    }

    APS5_EXPORT("6YRHhh5mHCs", unknown_6YRHhh5mHCs_stub);
    int APS5_VABI unknown_6YRHhh5mHCs_stub(void) {
        NotImplemented_nid_no_patch("unknown_6YRHhh5mHCs_stub");
        return 0;
    }

    APS5_EXPORT("f85orjx7qts", unknown_f85orjx7qts_stub);
    int APS5_VABI unknown_f85orjx7qts_stub(void) {
        NotImplemented_nid_no_patch("unknown_f85orjx7qts_stub");
        return 0;
    }

    APS5_EXPORT("MYRtYhojKdA", unknown_MYRtYhojKdA_stub);
    int APS5_VABI unknown_MYRtYhojKdA_stub(void) {
        NotImplemented_nid_no_patch("unknown_MYRtYhojKdA_stub");
        return 0;
    }

    APS5_EXPORT("dGYo9mE8K2A", unknown_dGYo9mE8K2A_stub);
    int APS5_VABI unknown_dGYo9mE8K2A_stub(void) {
        NotImplemented_nid_no_patch("unknown_dGYo9mE8K2A_stub");
        return 0;
    }

    APS5_EXPORT("xZqiZvmcp9k", unknown_xZqiZvmcp9k_stub);
    int APS5_VABI unknown_xZqiZvmcp9k_stub(void) {
        NotImplemented_nid_no_patch("unknown_xZqiZvmcp9k_stub");
        return 0;
    }

    APS5_EXPORT("W0j6vCxh9Pc", unknown_W0j6vCxh9Pc_stub);
    int APS5_VABI unknown_W0j6vCxh9Pc_stub(void) {
        NotImplemented_nid_no_patch("unknown_W0j6vCxh9Pc_stub");
        return 0;
    }

}

// ===== Auto-generated: unresolved NIDs from Limbo.PS4-PRELUDE =====
APS5_EXPORT("+BzXYkqYeLE", unknown__PLUS_BzXYkqYeLE_stub);
int APS5_VABI unknown__PLUS_BzXYkqYeLE_stub(void) {
    NotImplemented_nid_no_patch("scePthreadSetspecific");
    return 0;
}

APS5_EXPORT("+P6FRGH4LfA", memmove_nid_postfix);
APS5_EXPORT("+RhzSuuXwxo", unknown__PLUS_RhzSuuXwxo_stub);
int APS5_VABI unknown__PLUS_RhzSuuXwxo_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusSetDataVUser");
    return 0;
}

APS5_EXPORT("+anuSx2avHQ", unknown__PLUS_anuSx2avHQ_stub);
int APS5_VABI unknown__PLUS_anuSx2avHQ_stub(void) {
    NotImplemented_nid_no_patch("sceNpInGameMessageDeleteHandle");
    return 0;
}

APS5_EXPORT("+r3rMFwItV4", unknown__PLUS_r3rMFwItV4_stub);
int APS5_VABI unknown__PLUS_r3rMFwItV4_stub(void) {
    NotImplemented_nid_no_patch("sceKernelPread");
    return 0;
}

APS5_EXPORT("-2IRUCO--PM", unknown__MINUS_2IRUCO_MINUS__MINUS_PM_stub);
int APS5_VABI unknown__MINUS_2IRUCO_MINUS__MINUS_PM_stub(void) {
    NotImplemented_nid_no_patch("sceKernelReadTsc");
    return 0;
}

APS5_EXPORT("-6srIGbLTIU", unknown__MINUS_6srIGbLTIU_stub);
int APS5_VABI unknown__MINUS_6srIGbLTIU_stub(void) {
    NotImplemented_nid_no_patch("scePngDecQueryMemorySize");
    return 0;
}

APS5_EXPORT("-Bl9-SZ2noc", unknown__MINUS_Bl9_MINUS_SZ2noc_stub);
int APS5_VABI unknown__MINUS_Bl9_MINUS_SZ2noc_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt6_WinitC1Ev");
    return 0;
}

APS5_EXPORT("-L+-8F0+gBc", unknown__MINUS_L_PLUS__MINUS_8F0_PLUS_gBc_stub);
int APS5_VABI unknown__MINUS_L_PLUS__MINUS_8F0_PLUS_gBc_stub(void) {
    NotImplemented_nid_no_patch("_ZTVSt13runtime_error");
    return 0;
}

APS5_EXPORT("-LFO7jhD5CE", unknown__MINUS_LFO7jhD5CE_stub);
int APS5_VABI unknown__MINUS_LFO7jhD5CE_stub(void) {
    NotImplemented_nid_no_patch("ungetc");
    return 0;
}

APS5_EXPORT("-SUR+UoLS6c", unknown__MINUS_SUR_PLUS_UoLS6c_stub);
int APS5_VABI unknown__MINUS_SUR_PLUS_UoLS6c_stub(void) {
    NotImplemented_nid_no_patch("sceNpTssGetData");
    return 0;
}

APS5_EXPORT("-Wreprtu0Qs", unknown__MINUS_Wreprtu0Qs_stub);
int APS5_VABI unknown__MINUS_Wreprtu0Qs_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetdetachstate");
    return 0;
}

APS5_EXPORT("0K1yQ6Lv-Yc", unknown_0K1yQ6Lv_MINUS_Yc_stub);
int APS5_VABI unknown_0K1yQ6Lv_MINUS_Yc_stub(void) {
    NotImplemented_nid_no_patch("sceSslTerm");
    return 0;
}

APS5_EXPORT("0UvTFeomAUM", unknown_0UvTFeomAUM_stub);
int APS5_VABI unknown_0UvTFeomAUM_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingActivateConnection");
    return 0;
}

APS5_EXPORT("0a2TBNfE3BU", unknown_0a2TBNfE3BU_stub);
int APS5_VABI unknown_0a2TBNfE3BU_stub(void) {
    NotImplemented_nid_no_patch("sceHttpGetStatusCode");
    return 0;
}

APS5_EXPORT("0aR2aWmQal4", unknown_0aR2aWmQal4_stub);
int APS5_VABI unknown_0aR2aWmQal4_stub(void) {
    NotImplemented_nid_no_patch("sceNpCommerceDialogInitialize");
    return 0;
}

APS5_EXPORT("0cBgduPRR+M", unknown_0cBgduPRR_PLUS_M_stub);
int APS5_VABI unknown_0cBgduPRR_PLUS_M_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlGetResult");
    return 0;
}

APS5_EXPORT("0hlfW1O4Aa4", unknown_0hlfW1O4Aa4_stub);
int APS5_VABI unknown_0hlfW1O4Aa4_stub(void) {
    NotImplemented_nid_no_patch("localeconv");
    return 0;
}

APS5_EXPORT("0x7rx8TKy2Y", unknown_0x7rx8TKy2Y_stub);
int APS5_VABI unknown_0x7rx8TKy2Y_stub(void) {
    NotImplemented_nid_no_patch("_Unlockfilelock");
    return 0;
}

APS5_EXPORT("1-LFLmRFxxM", unknown_1_MINUS_LFLmRFxxM_stub);
int APS5_VABI unknown_1_MINUS_LFLmRFxxM_stub(void) {
    NotImplemented_nid_no_patch("sceKernelMkdir");
    return 0;
}

APS5_EXPORT("188x57JYp0g", unknown_188x57JYp0g_stub);
int APS5_VABI unknown_188x57JYp0g_stub(void) {
    NotImplemented_nid_no_patch("sceKernelCreateSema");
    return 0;
}

APS5_EXPORT("18B2NS1y9UU", unknown_18B2NS1y9UU_stub);
int APS5_VABI unknown_18B2NS1y9UU_stub(void) {
    NotImplemented_nid_no_patch("sceRtcGetCurrentTick");
    return 0;
}

APS5_EXPORT("1Pk0qZQGeWo", unknown_1Pk0qZQGeWo_stub);
int APS5_VABI unknown_1Pk0qZQGeWo_stub(void) {
    NotImplemented_nid_no_patch("sscanf");
    return 0;
}

APS5_EXPORT("1dMndqL-QgE", unknown_1dMndqL_MINUS_QgE_stub);
int APS5_VABI unknown_1dMndqL_MINUS_QgE_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterCensorComment");
    return 0;
}

APS5_EXPORT("1e2BNwI-XzE", unknown_1e2BNwI_MINUS_XzE_stub);
int APS5_VABI unknown_1e2BNwI_MINUS_XzE_stub(void) {
    NotImplemented_nid_no_patch("sceHttpSendRequest");
    return 0;
}

APS5_EXPORT("1i7kmKbX6hk", unknown_1i7kmKbX6hk_stub);
int APS5_VABI unknown_1i7kmKbX6hk_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreAbortRequest");
    return 0;
}

APS5_EXPORT("1j3S3n-tTW4", unknown_1j3S3n_MINUS_tTW4_stub);
int APS5_VABI unknown_1j3S3n_MINUS_tTW4_stub(void) {
    NotImplemented_nid_no_patch("sceKernelGetTscFrequency");
    return 0;
}

APS5_EXPORT("1jfXLRVzisc", unknown_1jfXLRVzisc_stub);
int APS5_VABI unknown_1jfXLRVzisc_stub(void) {
    NotImplemented_nid_no_patch("sceKernelUsleep");
    return 0;
}

APS5_EXPORT("1n37q1Bvc5Y", unknown_1n37q1Bvc5Y_stub);
int APS5_VABI unknown_1n37q1Bvc5Y_stub(void) {
    NotImplemented_nid_no_patch("sceSystemServiceGetDisplaySafeAreaInfo");
    return 0;
}

APS5_EXPORT("1uJgoVq3bQU", unknown_1uJgoVq3bQU_stub);
int APS5_VABI unknown_1uJgoVq3bQU_stub(void) {
    NotImplemented_nid_no_patch("_Getptolower");
    return 0;
}

APS5_EXPORT("2HnmKiLmV6s", unknown_2HnmKiLmV6s_stub);
int APS5_VABI unknown_2HnmKiLmV6s_stub(void) {
    NotImplemented_nid_no_patch("_Atomic_fetch_sub_4");
    return 0;
}

APS5_EXPORT("2Of0f+3mhhE", unknown_2Of0f_PLUS_3mhhE_stub);
int APS5_VABI unknown_2Of0f_PLUS_3mhhE_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexDestroy");
    return 0;
}

APS5_EXPORT("2Tb92quprl0", unknown_2Tb92quprl0_stub);
int APS5_VABI unknown_2Tb92quprl0_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondInit");
    return 0;
}

APS5_EXPORT("2Z+PpY6CaJg", unknown_2Z_PLUS_PpY6CaJg_stub);
int APS5_VABI unknown_2Z_PLUS_PpY6CaJg_stub(void) {
    NotImplemented_nid_no_patch("pthread_mutex_unlock");
    return 0;
}

APS5_EXPORT("2edrkr0c-wg", unknown_2edrkr0c_MINUS_wg_stub);
int APS5_VABI unknown_2edrkr0c_MINUS_wg_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiUnregisterServicePushEventCallback");
    return 0;
}

APS5_EXPORT("304ooNZxWDY", unknown_304ooNZxWDY_stub);
int APS5_VABI unknown_304ooNZxWDY_stub(void) {
    NotImplemented_nid_no_patch("sceNetRecvfrom");
    return 0;
}

APS5_EXPORT("32HQAQdwM2o", unknown_32HQAQdwM2o_stub);
int APS5_VABI unknown_32HQAQdwM2o_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataMount");
    return 0;
}

APS5_EXPORT("3GPpjQdAMTw", unknown_3GPpjQdAMTw_stub);
int APS5_VABI unknown_3GPpjQdAMTw_stub(void) {
    NotImplemented_nid_no_patch("__cxa_guard_acquire");
    return 0;
}

APS5_EXPORT("3KOuC4RmZZU", unknown_3KOuC4RmZZU_stub);
int APS5_VABI unknown_3KOuC4RmZZU_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingInitialize");
    return 0;
}

APS5_EXPORT("3Zl8BePTh9Y", unknown_3Zl8BePTh9Y_stub);
int APS5_VABI unknown_3Zl8BePTh9Y_stub(void) {
    NotImplemented_nid_no_patch("sceNpCheckCallback");
    return 0;
}

APS5_EXPORT("3bh2aBvvmvM", unknown_3bh2aBvvmvM_stub);
int APS5_VABI unknown_3bh2aBvvmvM_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusCreateRequest");
    return 0;
}

APS5_EXPORT("3cUUypQzMiI", unknown_3cUUypQzMiI_stub);
int APS5_VABI unknown_3cUUypQzMiI_stub(void) {
    NotImplemented_nid_no_patch("__cxa_begin_catch");
    return 0;
}

APS5_EXPORT("3kg7rT0NQIs", unknown_3kg7rT0NQIs_stub);
int APS5_VABI unknown_3kg7rT0NQIs_stub(void) {
    NotImplemented_nid_no_patch("scePthreadExit");
    return 0;
}

APS5_EXPORT("3qxgM4ezETA", unknown_3qxgM4ezETA_stub);
int APS5_VABI unknown_3qxgM4ezETA_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetaffinity");
    return 0;
}

APS5_EXPORT("4+h9EzwKF4I", unknown_4_PLUS_h9EzwKF4I_stub);
int APS5_VABI unknown_4_PLUS_h9EzwKF4I_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetschedpolicy");
    return 0;
}

APS5_EXPORT("4UFagYlfuAM", unknown_4UFagYlfuAM_stub);
int APS5_VABI unknown_4UFagYlfuAM_stub(void) {
    NotImplemented_nid_no_patch("sceRazorCaptureSinceLastFlip");
    return 0;
}

APS5_EXPORT("4tPhsP6FpDI", unknown_4tPhsP6FpDI_stub);
int APS5_VABI unknown_4tPhsP6FpDI_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataDialogOpen");
    return 0;
}

APS5_EXPORT("4wSze92BhLI", unknown_4wSze92BhLI_stub);
int APS5_VABI unknown_4wSze92BhLI_stub(void) {
    NotImplemented_nid_no_patch("sceKernelWrite");
    return 0;
}

APS5_EXPORT("5Mn7TYwpl30", unknown_5Mn7TYwpl30_stub);
int APS5_VABI unknown_5Mn7TYwpl30_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiDeleteHandle");
    return 0;
}

APS5_EXPORT("5PfqUBaQf4g", unknown_5PfqUBaQf4g_stub);
int APS5_VABI unknown_5PfqUBaQf4g_stub(void) {
    NotImplemented_nid_no_patch("_ZSt4cout");
    return 0;
}

APS5_EXPORT("5lhvOqheFBA", unknown_5lhvOqheFBA_stub);
int APS5_VABI unknown_5lhvOqheFBA_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2GetRoomMemberDataInternal");
    return 0;
}

APS5_EXPORT("5yYjEdd4t8Y", unknown_5yYjEdd4t8Y_stub);
int APS5_VABI unknown_5yYjEdd4t8Y_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingCreateContext");
    return 0;
}

APS5_EXPORT("656LMQSrg6U", unknown_656LMQSrg6U_stub);
int APS5_VABI unknown_656LMQSrg6U_stub(void) {
    NotImplemented_nid_no_patch("sceSystemServiceReceiveEvent");
    return 0;
}

APS5_EXPORT("6UgtwV+0zb4", unknown_6UgtwV_PLUS_0zb4_stub);
int APS5_VABI unknown_6UgtwV_PLUS_0zb4_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCreate");
    return 0;
}

APS5_EXPORT("6bwFkosYRQg", unknown_6bwFkosYRQg_stub);
int APS5_VABI unknown_6bwFkosYRQg_stub(void) {
    NotImplemented_nid_no_patch("sceNpAuthCreateRequest");
    return 0;
}

APS5_EXPORT("6fIC3XKt2k0", unknown_6fIC3XKt2k0_stub);
int APS5_VABI unknown_6fIC3XKt2k0_stub(void) {
    NotImplemented_nid_no_patch("sceMsgDialogUpdateStatus");
    return 0;
}

APS5_EXPORT("743ZzEBzlV8", unknown_743ZzEBzlV8_stub);
int APS5_VABI unknown_743ZzEBzlV8_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiGetHttpResponseHeaderValueLength");
    return 0;
}

APS5_EXPORT("79M-JqvvGo0", unknown_79M_MINUS_JqvvGo0_stub);
int APS5_VABI unknown_79M_MINUS_JqvvGo0_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiCreateHandle");
    return 0;
}

APS5_EXPORT("7Bt5pBC-Aco", unknown_7Bt5pBC_MINUS_Aco_stub);
int APS5_VABI unknown_7Bt5pBC_MINUS_Aco_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataGetSaveDataMemory");
    return 0;
}

APS5_EXPORT("7H0iTOciTLo", unknown_7H0iTOciTLo_stub);
int APS5_VABI unknown_7H0iTOciTLo_stub(void) {
    NotImplemented_nid_no_patch("pthread_mutex_lock");
    return 0;
}

APS5_EXPORT("7Ly52zaL44Q", asin_nid_postfix);
APS5_EXPORT("7PkSz+qnTto", unknown_7PkSz_PLUS_qnTto_stub);
int APS5_VABI unknown_7PkSz_PLUS_qnTto_stub(void) {
    NotImplemented_nid_no_patch("fsetpos");
    return 0;
}

APS5_EXPORT("7SuMUlN7Q6I", unknown_7SuMUlN7Q6I_stub);
int APS5_VABI unknown_7SuMUlN7Q6I_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreGetFriendsRankingAsync");
    return 0;
}

APS5_EXPORT("7jdAXK+2fMo", unknown_7jdAXK_PLUS_2fMo_stub);
int APS5_VABI unknown_7jdAXK_PLUS_2fMo_stub(void) {
    NotImplemented_nid_no_patch("sceAjmBatchJobRunSplitBufferRa");
    return 0;
}

APS5_EXPORT("7pNKcscKrf8", unknown_7pNKcscKrf8_stub);
int APS5_VABI unknown_7pNKcscKrf8_stub(void) {
    NotImplemented_nid_no_patch("_Stoll");
    return 0;
}

APS5_EXPORT("7uhBFWRAS60", unknown_7uhBFWRAS60_stub);
int APS5_VABI unknown_7uhBFWRAS60_stub(void) {
    NotImplemented_nid_no_patch("sceKernelClearEventFlag");
    return 0;
}

APS5_EXPORT("8533Q+LU7EQ", unknown_8533Q_PLUS_LU7EQ_stub);
int APS5_VABI unknown_8533Q_PLUS_LU7EQ_stub(void) {
    NotImplemented_nid_no_patch("sceNpLookupCreateTitleCtx");
    return 0;
}

APS5_EXPORT("85zul--eGXs", unknown_85zul_MINUS__MINUS_eGXs_stub);
int APS5_VABI unknown_85zul_MINUS__MINUS_eGXs_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataSetParam");
    return 0;
}

APS5_EXPORT("88Vv-AzHVj8", fmodf_nid_postfix);
APS5_EXPORT("8G2LB+A3rzg", unknown_8G2LB_PLUS_A3rzg_stub);
int APS5_VABI unknown_8G2LB_PLUS_A3rzg_stub(void) {
    NotImplemented_nid_no_patch("atexit");
    return 0;
}

APS5_EXPORT("8XKR6wa64iQ", unknown_8XKR6wa64iQ_stub);
int APS5_VABI unknown_8XKR6wa64iQ_stub(void) {
    NotImplemented_nid_no_patch("sceInvitationDialogGetResult");
    return 0;
}

APS5_EXPORT("8kuIzUw6utQ", unknown_8kuIzUw6utQ_stub);
int APS5_VABI unknown_8kuIzUw6utQ_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreGetFriendsRanking");
    return 0;
}

APS5_EXPORT("8mql9OcQnd4", unknown_8mql9OcQnd4_stub);
int APS5_VABI unknown_8mql9OcQnd4_stub(void) {
    NotImplemented_nid_no_patch("sceKernelDeleteEventFlag");
    return 0;
}

APS5_EXPORT("8u8lPzUEq+U", memchr_nid_postfix);
APS5_EXPORT("8zsu04XNsZ4", unknown_8zsu04XNsZ4_stub);
int APS5_VABI unknown_8zsu04XNsZ4_stub(void) {
    NotImplemented_nid_no_patch("expf");
    return 0;
}

APS5_EXPORT("99b82IKXpH4", unknown_99b82IKXpH4_stub);
int APS5_VABI unknown_99b82IKXpH4_stub(void) {
    NotImplemented_nid_no_patch("sceAppContentAppParamGetInt");
    return 0;
}

APS5_EXPORT("9LCjpWyQ5Zc", pow_nid_postfix);
APS5_EXPORT("9T2pDF2Ryqg", unknown_9T2pDF2Ryqg_stub);
int APS5_VABI unknown_9T2pDF2Ryqg_stub(void) {
    NotImplemented_nid_no_patch("sceNetHtonl");
    return 0;
}

APS5_EXPORT("9UK1vLZQft4", unknown_9UK1vLZQft4_stub);
int APS5_VABI unknown_9UK1vLZQft4_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexLock");
    return 0;
}

APS5_EXPORT("9mZEgoiEq6Y", unknown_9mZEgoiEq6Y_stub);
int APS5_VABI unknown_9mZEgoiEq6Y_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreGetRankingByNpId");
    return 0;
}

APS5_EXPORT("9nf8joUTSaQ", unknown_9nf8joUTSaQ_stub);
int APS5_VABI unknown_9nf8joUTSaQ_stub(void) {
    NotImplemented_nid_no_patch("_Unlocksyslock");
    return 0;
}

APS5_EXPORT("9rAeANT2tyE", unknown_9rAeANT2tyE_stub);
int APS5_VABI unknown_9rAeANT2tyE_stub(void) {
    NotImplemented_nid_no_patch("__cxa_guard_release");
    return 0;
}

APS5_EXPORT("9thMn+uB1is", unknown_9thMn_PLUS_uB1is_stub);
int APS5_VABI unknown_9thMn_PLUS_uB1is_stub(void) {
    NotImplemented_nid_no_patch("sceRazorCaptureCommandBuffersOnlySinceLastFlip");
    return 0;
}

APS5_EXPORT("A2CQ3kgSopQ", unknown_A2CQ3kgSopQ_stub);
int APS5_VABI unknown_A2CQ3kgSopQ_stub(const void* restriction) {
    // sceNpSetContentRestriction: silently succeed - no content restrictions needed
    (void)restriction;
    return 0;
}

APS5_EXPORT("A9cVMUtEp4Y", unknown_A9cVMUtEp4Y_stub);
int APS5_VABI unknown_A9cVMUtEp4Y_stub(void) {
    NotImplemented_nid_no_patch("sceHttpInit");
    return 0;
}

APS5_EXPORT("AEJdIVZTEmo", qsort_nid_postfix);
APS5_EXPORT("AHxyhN96dy4", unknown_AHxyhN96dy4_stub);
int APS5_VABI unknown_AHxyhN96dy4_stub(void) {
    NotImplemented_nid_no_patch("ferror");
    return 0;
}

APS5_EXPORT("ANJssPz3mY0", unknown_ANJssPz3mY0_stub);
int APS5_VABI unknown_ANJssPz3mY0_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreRecordScoreAsync");
    return 0;
}

APS5_EXPORT("AUVfU6byg3c", unknown_AUVfU6byg3c_stub);
int APS5_VABI unknown_AUVfU6byg3c_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2KickoutRoomMember");
    return 0;
}

APS5_EXPORT("AUXVxWeJU-A", unknown_AUXVxWeJU_MINUS_A_stub);
int APS5_VABI unknown_AUXVxWeJU_MINUS_A_stub(void) {
    NotImplemented_nid_no_patch("sceKernelUnlink");
    return 0;
}

APS5_EXPORT("AV6ipCNa4Rw", strcasecmp_nid_postfix);
APS5_EXPORT("Aeu5wVKkF9w", unknown_Aeu5wVKkF9w_stub);
int APS5_VABI unknown_Aeu5wVKkF9w_stub(void) {
    NotImplemented_nid_no_patch("sceHttpCreateRequestWithURL");
    return 0;
}

APS5_EXPORT("BYIZGKm6bO4", unknown_BYIZGKm6bO4_stub);
int APS5_VABI unknown_BYIZGKm6bO4_stub(void) {
    NotImplemented_nid_no_patch("sceNpBandwidthTestGetStatus");
    return 0;
}

APS5_EXPORT("BmMjYxmew1w", unknown_BmMjYxmew1w_stub);
int APS5_VABI unknown_BmMjYxmew1w_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondTimedwait");
    return 0;
}

APS5_EXPORT("Bn2ZF4ZjeuQ", unknown_Bn2ZF4ZjeuQ_stub);
int APS5_VABI unknown_Bn2ZF4ZjeuQ_stub(void) {
    NotImplemented_nid_no_patch("sceFiosFHReadSync");
    return 0;
}

APS5_EXPORT("BpFoboUJoZU", unknown_BpFoboUJoZU_stub);
int APS5_VABI unknown_BpFoboUJoZU_stub(void) {
    NotImplemented_nid_no_patch("sceKernelCreateEventFlag");
    return 0;
}

APS5_EXPORT("Bq8m04PN1zw", unknown_Bq8m04PN1zw_stub);
int APS5_VABI unknown_Bq8m04PN1zw_stub(void) {
    NotImplemented_nid_no_patch("_ZTVSt12system_error");
    return 0;
}

APS5_EXPORT("CSIMDsVjs-g", unknown_CSIMDsVjs_MINUS_g_stub);
int APS5_VABI unknown_CSIMDsVjs_MINUS_g_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2JoinRoom");
    return 0;
}

APS5_EXPORT("CcIH40dYS88", unknown_CcIH40dYS88_stub);
int APS5_VABI unknown_CcIH40dYS88_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusDeleteRequest");
    return 0;
}

APS5_EXPORT("CdWp0oHWGr0", unknown_CdWp0oHWGr0_stub);
int APS5_VABI unknown_CdWp0oHWGr0_stub(void) {
    NotImplemented_nid_no_patch("sceUserServiceGetInitialUser");
    return 0;
}

APS5_EXPORT("Cg4srZ6TKbU", unknown_Cg4srZ6TKbU_stub);
int APS5_VABI unknown_Cg4srZ6TKbU_stub(void) {
    NotImplemented_nid_no_patch("sceKernelRead");
    return 0;
}

APS5_EXPORT("D0OdFMjp46I", unknown_D0OdFMjp46I_stub);
int APS5_VABI unknown_D0OdFMjp46I_stub(void) {
    NotImplemented_nid_no_patch("sceKernelCreateEqueue");
    return 0;
}

APS5_EXPORT("DfSCDRA3EjY", unknown_DfSCDRA3EjY_stub);
int APS5_VABI unknown_DfSCDRA3EjY_stub(void) {
    NotImplemented_nid_no_patch("sceNpCommerceDialogOpen");
    return 0;
}

APS5_EXPORT("DfivPArhucg", memcmp_nid_postfix);
APS5_EXPORT("DscD1i9HX1w", unknown_DscD1i9HX1w_stub);
int APS5_VABI unknown_DscD1i9HX1w_stub(void) {
    NotImplemented_nid_no_patch("scePadResetLightBar");
    return 0;
}

APS5_EXPORT("DuW5ZqZv-70", unknown_DuW5ZqZv_MINUS_70_stub);
int APS5_VABI unknown_DuW5ZqZv_MINUS_70_stub(void) {
    NotImplemented_nid_no_patch("_ZNKSt9exception6_RaiseEv");
    return 0;
}

APS5_EXPORT("DzES9hQF4f4", unknown_DzES9hQF4f4_stub);
int APS5_VABI unknown_DzES9hQF4f4_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetschedparam");
    return 0;
}

APS5_EXPORT("E1Wrwd07Lr8", unknown_E1Wrwd07Lr8_stub);
int APS5_VABI unknown_E1Wrwd07Lr8_stub(int context) {
    // sceNpTrophyDestroyContext: silently succeed
    (void)context;
    return 0;
}

APS5_EXPORT("Ec63y59l9tw", unknown_Ec63y59l9tw_stub);
int APS5_VABI unknown_Ec63y59l9tw_stub(void) {
    NotImplemented_nid_no_patch("sceNpSetNpTitleId");
    return 0;
}

APS5_EXPORT("EotR8a3ASf4", unknown_EotR8a3ASf4_stub);
int APS5_VABI unknown_EotR8a3ASf4_stub(void) {
    NotImplemented_nid_no_patch("pthread_self");
    return 0;
}

APS5_EXPORT("F+eQlfcka98", unknown_F_PLUS_eQlfcka98_stub);
int APS5_VABI unknown_F_PLUS_eQlfcka98_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusGetMultiSlotVariable");
    return 0;
}

APS5_EXPORT("F8bUHwAG284", unknown_F8bUHwAG284_stub);
int APS5_VABI unknown_F8bUHwAG284_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexattrInit");
    return 0;
}

APS5_EXPORT("FQ9NFbBHb5Y", unknown_FQ9NFbBHb5Y_stub);
int APS5_VABI unknown_FQ9NFbBHb5Y_stub(void) {
    NotImplemented_nid_no_patch("_ZSt7_BADOFF");
    return 0;
}

APS5_EXPORT("GFhVUpRmbHE", unknown_GFhVUpRmbHE_stub);
int APS5_VABI unknown_GFhVUpRmbHE_stub(void) {
    NotImplemented_nid_no_patch("sceNpInGameMessageInitialize");
    return 0;
}

APS5_EXPORT("GQHCksS7aLs", unknown_GQHCksS7aLs_stub);
int APS5_VABI unknown_GQHCksS7aLs_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusGetDataVUser");
    return 0;
}

APS5_EXPORT("GZWjF-YIFFk", unknown_GZWjF_MINUS_YIFFk_stub);
int APS5_VABI unknown_GZWjF_MINUS_YIFFk_stub(void) {
    NotImplemented_nid_no_patch("asinf");
    return 0;
}

APS5_EXPORT("GpLQDNKICac", unknown_GpLQDNKICac_stub);
int APS5_VABI unknown_GpLQDNKICac_stub(void) {
    NotImplemented_nid_no_patch("sceNpCreateRequest");
    return 0;
}

APS5_EXPORT("H3uq7x0sZOI", unknown_H3uq7x0sZOI_stub);
int APS5_VABI unknown_H3uq7x0sZOI_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusDeleteNpTitleCtx");
    return 0;
}

APS5_EXPORT("H8AprKeZtNg", unknown_H8AprKeZtNg_stub);
int APS5_VABI unknown_H8AprKeZtNg_stub(void) {
    NotImplemented_nid_no_patch("_Stderr");
    return 0;
}

APS5_EXPORT("H8wG9Bk-nPc", unknown_H8wG9Bk_MINUS_nPc_stub);
int APS5_VABI unknown_H8wG9Bk_MINUS_nPc_stub(void) {
    NotImplemented_nid_no_patch("sceNpAuthDeleteRequest");
    return 0;
}

APS5_EXPORT("HLwz1fRIycA", unknown_HLwz1fRIycA_stub);
int APS5_VABI unknown_HLwz1fRIycA_stub(void) {
    NotImplemented_nid_no_patch("sceNpTrophyGetGameIcon");
    return 0;
}

APS5_EXPORT("HTrcDKlFKuM", unknown_HTrcDKlFKuM_stub);
int APS5_VABI unknown_HTrcDKlFKuM_stub(void) {
    NotImplemented_nid_no_patch("sceMsgDialogClose");
    return 0;
}

APS5_EXPORT("HXzjK9yI30k", unknown_HXzjK9yI30k_stub);
int APS5_VABI unknown_HXzjK9yI30k_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutAddFlipEvent");
    return 0;
}

APS5_EXPORT("Hi3onqHSN6M", unknown_Hi3onqHSN6M_stub);
int APS5_VABI unknown_Hi3onqHSN6M_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookDialogOpen");
    return 0;
}

APS5_EXPORT("HoqTrkS9c5Q", unknown_HoqTrkS9c5Q_stub);
int APS5_VABI unknown_HoqTrkS9c5Q_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2SetRoomMemberDataInternal");
    return 0;
}

APS5_EXPORT("HwEtHFCpU5U", unknown_HwEtHFCpU5U_stub);
int APS5_VABI unknown_HwEtHFCpU5U_stub(void) {
    NotImplemented_nid_no_patch("sceGameCustomDataDialogTerminate");
    return 0;
}

APS5_EXPORT("I88KChlynSs", unknown_I88KChlynSs_stub);
int APS5_VABI unknown_I88KChlynSs_stub(void) {
    NotImplemented_nid_no_patch("sceErrorDialogInitialize");
    return 0;
}

APS5_EXPORT("IEB+vgVoQbw", unknown_IEB_PLUS_vgVoQbw_stub);
int APS5_VABI unknown_IEB_PLUS_vgVoQbw_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterCreateAsyncRequest");
    return 0;
}

APS5_EXPORT("IOnSvHzqu6A", unknown_IOnSvHzqu6A_stub);
int APS5_VABI unknown_IOnSvHzqu6A_stub(void) {
    NotImplemented_nid_no_patch("sceKernelSetEventFlag");
    return 0;
}

APS5_EXPORT("Ik-KpLTlf7Q", unknown_Ik_MINUS_KpLTlf7Q_stub);
int APS5_VABI unknown_Ik_MINUS_KpLTlf7Q_stub(void) {
    NotImplemented_nid_no_patch("sceHttpTerm");
    return 0;
}

APS5_EXPORT("Iw2h0Jrrb5U", unknown_Iw2h0Jrrb5U_stub);
int APS5_VABI unknown_Iw2h0Jrrb5U_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2SendRoomMessage");
    return 0;
}

APS5_EXPORT("JO4yuTuMoKI", unknown_JO4yuTuMoKI_stub);
int APS5_VABI unknown_JO4yuTuMoKI_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlGetNatInfo");
    return 0;
}

APS5_EXPORT("JfEPXVxhFqA", unknown_JfEPXVxhFqA_stub);
int APS5_VABI unknown_JfEPXVxhFqA_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutInit");
    return 0;
}

APS5_EXPORT("Jraxifmoet4", unknown_Jraxifmoet4_stub);
int APS5_VABI unknown_Jraxifmoet4_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2GetRoomDataInternal");
    return 0;
}

APS5_EXPORT("JrwFIMzKNr0", unknown_JrwFIMzKNr0_stub);
int APS5_VABI unknown_JrwFIMzKNr0_stub(void) {
    NotImplemented_nid_no_patch("ldexp");
    return 0;
}

APS5_EXPORT("K7RlrTkI-mw", unknown_K7RlrTkI_MINUS_mw_stub);
int APS5_VABI unknown_K7RlrTkI_MINUS_mw_stub(void) {
    NotImplemented_nid_no_patch("sceNetPoolDestroy");
    return 0;
}

APS5_EXPORT("KBHxDjyk-jA", unknown_KBHxDjyk_MINUS_jA_stub);
int APS5_VABI unknown_KBHxDjyk_MINUS_jA_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreGetRankingByRange");
    return 0;
}

APS5_EXPORT("KK3Bdg1RWK0", unknown_KK3Bdg1RWK0_stub);
int APS5_VABI unknown_KK3Bdg1RWK0_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataDialogUpdateStatus");
    return 0;
}

APS5_EXPORT("Kl-TbrDU9YM", unknown_Kl_MINUS_TbrDU9YM_stub);
int APS5_VABI unknown_Kl_MINUS_TbrDU9YM_stub(void) {
    NotImplemented_nid_no_patch("sceFiosFHWriteSync");
    return 0;
}

APS5_EXPORT("KnNA1TEgtBI", unknown_KnNA1TEgtBI_stub);
int APS5_VABI unknown_KnNA1TEgtBI_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreCreateNpTitleCtx");
    return 0;
}

APS5_EXPORT("L-Q3LEjIbgA", unknown_L_MINUS_Q3LEjIbgA_stub);
int APS5_VABI unknown_L_MINUS_Q3LEjIbgA_stub(void) {
    NotImplemented_nid_no_patch("sceKernelMapDirectMemory");
    return 0;
}

APS5_EXPORT("LTov9gMEqCU", unknown_LTov9gMEqCU_stub);
int APS5_VABI unknown_LTov9gMEqCU_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8ios_base7_AddstdEPS_");
    return 0;
}

APS5_EXPORT("Lr8ovHH9l6A", unknown_Lr8ovHH9l6A_stub);
int APS5_VABI unknown_Lr8ovHH9l6A_stub(void) {
    NotImplemented_nid_no_patch("sceMsgDialogGetResult");
    return 0;
}

APS5_EXPORT("M2ZF-ClLhgY", unknown_M2ZF_MINUS_ClLhgY_stub);
int APS5_VABI unknown_M2ZF_MINUS_ClLhgY_stub(void) {
    NotImplemented_nid_no_patch("sceErrorDialogOpen");
    return 0;
}

APS5_EXPORT("MHur6qCsUus", unknown_MHur6qCsUus_stub);
int APS5_VABI unknown_MHur6qCsUus_stub(void) {
    NotImplemented_nid_no_patch("sceAjmFinalize");
    return 0;
}

APS5_EXPORT("MLWl90SFWNE", unknown_MLWl90SFWNE_stub);
int APS5_VABI unknown_MLWl90SFWNE_stub(void) {
    NotImplemented_nid_no_patch("_ZdaPv");
    return 0;
}

APS5_EXPORT("MpxhMh8QFro", fwrite_nid_postfix);
APS5_EXPORT("N17AK88NdD0", unknown_N17AK88NdD0_stub);
int APS5_VABI unknown_N17AK88NdD0_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutCursorSetPosition");
    return 0;
}

APS5_EXPORT("N2f485TmJms", unknown_N2f485TmJms_stub);
int APS5_VABI unknown_N2f485TmJms_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8ios_base7failureD1Ev");
    return 0;
}

APS5_EXPORT("NLwJ3q+64bY", unknown_NLwJ3q_PLUS_64bY_stub);
int APS5_VABI unknown_NLwJ3q_PLUS_64bY_stub(void) {
    NotImplemented_nid_no_patch("_ZSt7nothrow");
    return 0;
}

APS5_EXPORT("NPhw0UXaNrk", unknown_NPhw0UXaNrk_stub);
int APS5_VABI unknown_NPhw0UXaNrk_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingTerminate");
    return 0;
}

APS5_EXPORT("Nlev7Lg8k3A", unknown_Nlev7Lg8k3A_stub);
int APS5_VABI unknown_Nlev7Lg8k3A_stub(void) {
    NotImplemented_nid_no_patch("sceNetInit");
    return 0;
}

APS5_EXPORT("NxEI1KByvCI", unknown_NxEI1KByvCI_stub);
int APS5_VABI unknown_NxEI1KByvCI_stub(void) {
    NotImplemented_nid_no_patch("sceRtcParseDateTime");
    return 0;
}

APS5_EXPORT("ON7Sf5XEMmI", unknown_ON7Sf5XEMmI_stub);
int APS5_VABI unknown_ON7Sf5XEMmI_stub(void) {
    NotImplemented_nid_no_patch("sceNpInGameMessageSendData");
    return 0;
}

APS5_EXPORT("P330P3dFF68", unknown_P330P3dFF68_stub);
int APS5_VABI unknown_P330P3dFF68_stub(void) {
    NotImplemented_nid_no_patch("Need_sceLibc");
    return 0;
}

APS5_EXPORT("P6A3ytpsiYc", unknown_P6A3ytpsiYc_stub);
int APS5_VABI unknown_P6A3ytpsiYc_stub(void) {
    NotImplemented_nid_no_patch("sceHttpDeleteConnection");
    return 0;
}

APS5_EXPORT("PDX01ziUz+4", unknown_PDX01ziUz_PLUS_4_stub);
int APS5_VABI unknown_PDX01ziUz_PLUS_4_stub(void) {
    NotImplemented_nid_no_patch("_ZSt13_Syserror_mapi");
    return 0;
}

APS5_EXPORT("PfQ+f6ws764", unknown_PfQ_PLUS_f6ws764_stub);
int APS5_VABI unknown_PfQ_PLUS_f6ws764_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiDeleteServicePushEventFilter");
    return 0;
}

APS5_EXPORT("PfSTDCgNMgc", unknown_PfSTDCgNMgc_stub);
int APS5_VABI unknown_PfSTDCgNMgc_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiRegisterPushEventCallback");
    return 0;
}

APS5_EXPORT("PkdLsRA4ON0", unknown_PkdLsRA4ON0_stub);
int APS5_VABI unknown_PkdLsRA4ON0_stub(void) {
    NotImplemented_nid_no_patch("sceGameCustomDataDialogUpdateStatus");
    return 0;
}

APS5_EXPORT("PrdHuuDekhY", unknown_PrdHuuDekhY_stub);
int APS5_VABI unknown_PrdHuuDekhY_stub(void) {
    NotImplemented_nid_no_patch("scePthreadKeyDelete");
    return 0;
}

APS5_EXPORT("Q3dyFuwGn64", unknown_Q3dyFuwGn64_stub);
int APS5_VABI unknown_Q3dyFuwGn64_stub(void) {
    NotImplemented_nid_no_patch("sceAjmModuleRegister");
    return 0;
}

APS5_EXPORT("Q4qBuN-c0ZM", unknown_Q4qBuN_MINUS_c0ZM_stub);
int APS5_VABI unknown_Q4qBuN_MINUS_c0ZM_stub(void) {
    NotImplemented_nid_no_patch("sceNetSocket");
    return 0;
}

APS5_EXPORT("QMFyLoqNxIg", unknown_QMFyLoqNxIg_stub);
int APS5_VABI unknown_QMFyLoqNxIg_stub(void) {
    NotImplemented_nid_no_patch("setvbuf");
    return 0;
}

APS5_EXPORT("QOQtbeDqsT4", unknown_QOQtbeDqsT4_stub);
int APS5_VABI unknown_QOQtbeDqsT4_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutOutput");
    return 0;
}

APS5_EXPORT("Qazy8LmXTvw", ftell_nid_postfix);
APS5_EXPORT("QbD+eENEwo8", unknown_QbD_PLUS_eENEwo8_stub);
int APS5_VABI unknown_QbD_PLUS_eENEwo8_stub(void) {
    NotImplemented_nid_no_patch("scePngDecDelete");
    return 0;
}

APS5_EXPORT("QhnyReteJ1M", unknown_QhnyReteJ1M_stub);
int APS5_VABI unknown_QhnyReteJ1M_stub(void) {
    NotImplemented_nid_no_patch("sceGnmDrawInitDefaultHardwareState175");
    return 0;
}

APS5_EXPORT("QrZZdJ8XsX0", fputs_nid_postfix);
APS5_EXPORT("QxqK-IdpumU", unknown_QxqK_MINUS_IdpumU_stub);
int APS5_VABI unknown_QxqK_MINUS_IdpumU_stub(void) {
    NotImplemented_nid_no_patch("_Getpmbstate");
    return 0;
}

APS5_EXPORT("R1Jvn8bSCW8", unknown_R1Jvn8bSCW8_stub);
int APS5_VABI unknown_R1Jvn8bSCW8_stub(void) {
    NotImplemented_nid_no_patch("sceKernelDeleteSema");
    return 0;
}

APS5_EXPORT("R9lA82OraNs", unknown_R9lA82OraNs_stub);
int APS5_VABI unknown_R9lA82OraNs_stub(void) {
    NotImplemented_nid_no_patch("sceAppContentInitialize");
    return 0;
}

APS5_EXPORT("RR4novUEENY", unknown_RR4novUEENY_stub);
int APS5_VABI unknown_RR4novUEENY_stub(void) {
    NotImplemented_nid_no_patch("scePadSetLightBar");
    return 0;
}

APS5_EXPORT("Rbvt+5Y2iEw", unknown_Rbvt_PLUS_5Y2iEw_stub);
int APS5_VABI unknown_Rbvt_PLUS_5Y2iEw_stub(void) {
    NotImplemented_nid_no_patch("sceNetNtohs");
    return 0;
}

APS5_EXPORT("Rqm2OnZMCz0", unknown_Rqm2OnZMCz0_stub);
int APS5_VABI unknown_Rqm2OnZMCz0_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlUnregisterCallback");
    return 0;
}

APS5_EXPORT("S7QTn72PrDw", unknown_S7QTn72PrDw_stub);
int APS5_VABI unknown_S7QTn72PrDw_stub(void) {
    NotImplemented_nid_no_patch("sceNpDeleteRequest");
    return 0;
}

APS5_EXPORT("SHlt7EhOtqA", unknown_SHlt7EhOtqA_stub);
int APS5_VABI unknown_SHlt7EhOtqA_stub(void) {
    NotImplemented_nid_no_patch("fgetpos");
    return 0;
}

APS5_EXPORT("T6tnM1Uti4g", unknown_T6tnM1Uti4g_stub);
int APS5_VABI unknown_T6tnM1Uti4g_stub(void) {
    NotImplemented_nid_no_patch("sceNpLookupNpId");
    return 0;
}

APS5_EXPORT("T72hz6ffq08", unknown_T72hz6ffq08_stub);
int APS5_VABI unknown_T72hz6ffq08_stub(void) {
    NotImplemented_nid_no_patch("scePthreadYield");
    return 0;
}

APS5_EXPORT("T7uyNqP7vQA", tan_nid_postfix);
APS5_EXPORT("UTXzJbWhhTE", unknown_UTXzJbWhhTE_stub);
int APS5_VABI unknown_UTXzJbWhhTE_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetstacksize");
    return 0;
}

APS5_EXPORT("UTrpOVLcoOA", unknown_UTrpOVLcoOA_stub);
int APS5_VABI unknown_UTrpOVLcoOA_stub(void) {
    NotImplemented_nid_no_patch("vsscanf");
    return 0;
}

APS5_EXPORT("Up36PTk687E", unknown_Up36PTk687E_stub);
int APS5_VABI unknown_Up36PTk687E_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutOpen");
    return 0;
}

APS5_EXPORT("Uw3OTZFPNt4", unknown_Uw3OTZFPNt4_stub);
int APS5_VABI unknown_Uw3OTZFPNt4_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt6_WinitD1Ev");
    return 0;
}

APS5_EXPORT("VfRSmPmj8Q8", unknown_VfRSmPmj8Q8_stub);
int APS5_VABI unknown_VfRSmPmj8Q8_stub(void) {
    NotImplemented_nid_no_patch("sceNpRegisterStateCallback");
    return 0;
}

APS5_EXPORT("Vo5V8KAwCmk", unknown_Vo5V8KAwCmk_stub);
int APS5_VABI unknown_Vo5V8KAwCmk_stub(void) {
    NotImplemented_nid_no_patch("sceSystemServiceHideSplashScreen");
    return 0;
}

APS5_EXPORT("VtyS8XLBqNE", unknown_VtyS8XLBqNE_stub);
int APS5_VABI unknown_VtyS8XLBqNE_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookGetAccessToken");
    return 0;
}

APS5_EXPORT("VwJ5L0Higg0", unknown_VwJ5L0Higg0_stub);
int APS5_VABI unknown_VwJ5L0Higg0_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiGetHttpResponseHeaderValue");
    return 0;
}

APS5_EXPORT("W0Hpm2X0uPE", unknown_W0Hpm2X0uPE_stub);
int APS5_VABI unknown_W0Hpm2X0uPE_stub(void) {
    NotImplemented_nid_no_patch("scePthreadSetprio");
    return 0;
}

APS5_EXPORT("WC216DD3El4", unknown_WC216DD3El4_stub);
int APS5_VABI unknown_WC216DD3El4_stub(void) {
    NotImplemented_nid_no_patch("scePngDecDecode");
    return 0;
}

APS5_EXPORT("WKAXJ4XBPQ4", unknown_WKAXJ4XBPQ4_stub);
int APS5_VABI unknown_WKAXJ4XBPQ4_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondWait");
    return 0;
}

APS5_EXPORT("WWiGuh9XfgQ", unknown_WWiGuh9XfgQ_stub);
int APS5_VABI unknown_WWiGuh9XfgQ_stub(void) {
    NotImplemented_nid_no_patch("sceErrorDialogUpdateStatus");
    return 0;
}

APS5_EXPORT("WfAiBW8Wcek", unknown_WfAiBW8Wcek_stub);
int APS5_VABI unknown_WfAiBW8Wcek_stub(void) {
    NotImplemented_nid_no_patch("sceAjmBatchErrorDump");
    return 0;
}

APS5_EXPORT("Wi7DtlLV+KI", unknown_Wi7DtlLV_PLUS_KI_stub);
int APS5_VABI unknown_Wi7DtlLV_PLUS_KI_stub(void) {
    NotImplemented_nid_no_patch("sceAjmModuleUnregister");
    return 0;
}

APS5_EXPORT("XDncXQIJUSk", unknown_XDncXQIJUSk_stub);
int APS5_VABI unknown_XDncXQIJUSk_stub(void) {
    NotImplemented_nid_no_patch("sceNpGetOnlineId");
    return 0;
}

APS5_EXPORT("XOzszO4ONWU", unknown_XOzszO4ONWU_stub);
int APS5_VABI unknown_XOzszO4ONWU_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusGetData");
    return 0;
}

APS5_EXPORT("XwLA5cTHjt4", unknown_XwLA5cTHjt4_stub);
int APS5_VABI unknown_XwLA5cTHjt4_stub(void) {
    NotImplemented_nid_no_patch("__gxx_personality_v0");
    return 0;
}

APS5_EXPORT("YQ0navp+YIc", puts_nid_postfix);
APS5_EXPORT("YfmpW719rMo", unknown_YfmpW719rMo_stub);
int APS5_VABI unknown_YfmpW719rMo_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2CreateContext");
    return 0;
}

APS5_EXPORT("YndgXqQVV7c", unknown_YndgXqQVV7c_stub);
int APS5_VABI unknown_YndgXqQVV7c_stub(void) {
    NotImplemented_nid_no_patch("scePadReadState");
    return 0;
}

APS5_EXPORT("YuH2FA7azqQ", unknown_YuH2FA7azqQ_stub);
int APS5_VABI unknown_YuH2FA7azqQ_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataDialogTerminate");
    return 0;
}

APS5_EXPORT("YuOW3dDAKYc", unknown_YuOW3dDAKYc_stub);
int APS5_VABI unknown_YuOW3dDAKYc_stub(void) {
    NotImplemented_nid_no_patch("sceHttpUriEscape");
    return 0;
}

APS5_EXPORT("Z4wwCFiBELQ", unknown_Z4wwCFiBELQ_stub);
int APS5_VABI unknown_Z4wwCFiBELQ_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlTerm");
    return 0;
}

APS5_EXPORT("ZE6RNL+eLbk", unknown_ZE6RNL_PLUS_eLbk_stub);
int APS5_VABI unknown_ZE6RNL_PLUS_eLbk_stub(void) {
    NotImplemented_nid_no_patch("tanf");
    return 0;
}

APS5_EXPORT("ZL9FV4mJXxo", unknown_ZL9FV4mJXxo_stub);
int APS5_VABI unknown_ZL9FV4mJXxo_stub(void) {
    NotImplemented_nid_no_patch("__cxa_rethrow");
    return 0;
}

APS5_EXPORT("ZPD1YOKI+Kw", unknown_ZPD1YOKI_PLUS_Kw_stub);
int APS5_VABI unknown_ZPD1YOKI_PLUS_Kw_stub(void) {
    NotImplemented_nid_no_patch("sceRtcGetCurrentClockLocalTime");
    return 0;
}

APS5_EXPORT("ZkZhskCPXFw", unknown_ZkZhskCPXFw_stub);
int APS5_VABI unknown_ZkZhskCPXFw_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataInitialize");
    return 0;
}

APS5_EXPORT("ZtjspkJQ+vw", unknown_ZtjspkJQ_PLUS_vw_stub);
int APS5_VABI unknown_ZtjspkJQ_PLUS_vw_stub(void) {
    NotImplemented_nid_no_patch("_FSin");
    return 0;
}

APS5_EXPORT("Zxa0VhQVTsk", unknown_Zxa0VhQVTsk_stub);
int APS5_VABI unknown_Zxa0VhQVTsk_stub(void) {
    NotImplemented_nid_no_patch("sceKernelWaitSema");
    return 0;
}

APS5_EXPORT("aI+OeCz8xrQ", unknown_aI_PLUS_OeCz8xrQ_stub);
int APS5_VABI unknown_aI_PLUS_OeCz8xrQ_stub(void) {
    NotImplemented_nid_no_patch("scePthreadSelf");
    return 0;
}

APS5_EXPORT("aZK8lNei-Qw", fputc_nid_postfix);
APS5_EXPORT("b+uAV89IlxE", unknown_b_PLUS_uAV89IlxE_stub);
int APS5_VABI unknown_b_PLUS_uAV89IlxE_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutSetVolume");
    return 0;
}

APS5_EXPORT("b06Hh0DPEaE", unknown_b06Hh0DPEaE_stub);
int APS5_VABI unknown_b06Hh0DPEaE_stub(void) {
    NotImplemented_nid_no_patch("sceMsgDialogOpen");
    return 0;
}

APS5_EXPORT("b4qaXPzMJxo", unknown_b4qaXPzMJxo_stub);
int APS5_VABI unknown_b4qaXPzMJxo_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingTerminateConnection");
    return 0;
}

APS5_EXPORT("bErx49PgxyY", unknown_bErx49PgxyY_stub);
int APS5_VABI unknown_bErx49PgxyY_stub(void) {
    NotImplemented_nid_no_patch("sceNetBind");
    return 0;
}

APS5_EXPORT("byV+FWlAnB4", unknown_byV_PLUS_FWlAnB4_stub);
int APS5_VABI unknown_byV_PLUS_FWlAnB4_stub(void) {
    NotImplemented_nid_no_patch("_ZTVN10__cxxabiv117__class_type_infoE");
    return 0;
}

APS5_EXPORT("bzQExy189ZI", unknown_bzQExy189ZI_stub);
int APS5_VABI unknown_bzQExy189ZI_stub(void) {
    NotImplemented_nid_no_patch("_init_env");
    return 0;
}

APS5_EXPORT("c41UEHVtiEA", unknown_c41UEHVtiEA_stub);
int APS5_VABI unknown_c41UEHVtiEA_stub(void) {
    NotImplemented_nid_no_patch("_Stod");
    return 0;
}

APS5_EXPORT("c6aYoa47YgI", unknown_c6aYoa47YgI_stub);
int APS5_VABI unknown_c6aYoa47YgI_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusSetMultiSlotVariable");
    return 0;
}

APS5_EXPORT("cCXjU72Z0Ow", unknown_cCXjU72Z0Ow_stub);
int APS5_VABI unknown_cCXjU72Z0Ow_stub(void) {
    NotImplemented_nid_no_patch("_Sin");
    return 0;
}

APS5_EXPORT("cdqOFyupRS4", unknown_cdqOFyupRS4_stub);
int APS5_VABI unknown_cdqOFyupRS4_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookDialogTerminate");
    return 0;
}

APS5_EXPORT("cpCOXWMgha0", rand_nid_postfix);
APS5_EXPORT("dgJBaeJnGpo", unknown_dgJBaeJnGpo_stub);
int APS5_VABI unknown_dgJBaeJnGpo_stub(void) {
    NotImplemented_nid_no_patch("sceNetPoolCreate");
    return 0;
}

APS5_EXPORT("dl+4eHSzUu4", unknown_dl_PLUS_4eHSzUu4_stub);
int APS5_VABI unknown_dl_PLUS_4eHSzUu4_stub(void) {
    NotImplemented_nid_no_patch("sceAjmInitialize");
    return 0;
}

APS5_EXPORT("dmDybN--Fn8", unknown_dmDybN_MINUS__MINUS_Fn8_stub);
int APS5_VABI unknown_dmDybN_MINUS__MINUS_Fn8_stub(void) {
    NotImplemented_nid_no_patch("sceAjmBatchJobControlBufferRa");
    return 0;
}

APS5_EXPORT("eBL+l6HG9xk", unknown_eBL_PLUS_l6HG9xk_stub);
int APS5_VABI unknown_eBL_PLUS_l6HG9xk_stub(void) {
    NotImplemented_nid_no_patch("sceNpTrophyGetTrophyIcon");
    return 0;
}

APS5_EXPORT("eR2bZFAAU0Q", unknown_eR2bZFAAU0Q_stub);
int APS5_VABI unknown_eR2bZFAAU0Q_stub(void) {
    NotImplemented_nid_no_patch("sceSysmoduleUnloadModule");
    return 0;
}

APS5_EXPORT("eT2UsmTewbU", unknown_eT2UsmTewbU_stub);
int APS5_VABI unknown_eT2UsmTewbU_stub(void) {
    NotImplemented_nid_no_patch("_ZSt11_Xbad_allocv");
    return 0;
}

APS5_EXPORT("eV9wAD2riIA", unknown_eV9wAD2riIA_stub);
int APS5_VABI unknown_eV9wAD2riIA_stub(void) {
    NotImplemented_nid_no_patch("sceKernelStat");
    return 0;
}

APS5_EXPORT("eXbUSpEaTsA", unknown_eXbUSpEaTsA_stub);
int APS5_VABI unknown_eXbUSpEaTsA_stub(void) {
    NotImplemented_nid_no_patch("scePthreadAttrSetinheritsched");
    return 0;
}

APS5_EXPORT("ejekcaNQNq0", unknown_ejekcaNQNq0_stub);
int APS5_VABI unknown_ejekcaNQNq0_stub(void) {
    NotImplemented_nid_no_patch("sceKernelGettimeofday");
    return 0;
}

APS5_EXPORT("ekNvsT22rsY", unknown_ekNvsT22rsY_stub);
int APS5_VABI unknown_ekNvsT22rsY_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutOpen");
    return 0;
}

APS5_EXPORT("eoht7mQOCmo", unknown_eoht7mQOCmo_stub);
int APS5_VABI unknown_eoht7mQOCmo_stub(void) {
    NotImplemented_nid_no_patch("scePthreadGetspecific");
    return 0;
}

APS5_EXPORT("f1zwJ3jAI2k", unknown_f1zwJ3jAI2k_stub);
int APS5_VABI unknown_f1zwJ3jAI2k_stub(void) {
    NotImplemented_nid_no_patch("_Unwind_Resume");
    return 0;
}

APS5_EXPORT("f7uOxY9mM1U", unknown_f7uOxY9mM1U_stub);
int APS5_VABI unknown_f7uOxY9mM1U_stub(void) {
    NotImplemented_nid_no_patch("__stack_chk_guard");
    return 0;
}

APS5_EXPORT("fEPEwROdCwM", unknown_fEPEwROdCwM_stub);
int APS5_VABI unknown_fEPEwROdCwM_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutCursorDisable");
    return 0;
}

APS5_EXPORT("fFFkk0xfGWs", unknown_fFFkk0xfGWs_stub);
int APS5_VABI unknown_fFFkk0xfGWs_stub(void) {
    NotImplemented_nid_no_patch("sceAjmBatchStartBuffer");
    return 0;
}

APS5_EXPORT("fH46Lag88XY", unknown_fH46Lag88XY_stub);
int APS5_VABI unknown_fH46Lag88XY_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataDialogClose");
    return 0;
}

APS5_EXPORT("fJnpuVVBbKk", unknown_fJnpuVVBbKk_stub);
int APS5_VABI unknown_fJnpuVVBbKk_stub(void) {
    NotImplemented_nid_no_patch("_Znwm");
    return 0;
}

APS5_EXPORT("fffwELXNVFA", fprintf_nid_postfix);
APS5_EXPORT("fiOgmWkP+Xc", unknown_fiOgmWkP_PLUS_Xc_stub);
int APS5_VABI unknown_fiOgmWkP_PLUS_Xc_stub(void) {
    NotImplemented_nid_no_patch("fmax");
    return 0;
}

APS5_EXPORT("fjV7C8H0Y8k", unknown_fjV7C8H0Y8k_stub);
int APS5_VABI unknown_fjV7C8H0Y8k_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookDialogUpdateStatus");
    return 0;
}

APS5_EXPORT("g+PZd2hiacg", unknown_g_PLUS_PZd2hiacg_stub);
int APS5_VABI unknown_g_PLUS_PZd2hiacg_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondDestroy");
    return 0;
}

APS5_EXPORT("g8cM39EUZ6o", unknown_g8cM39EUZ6o_stub);
int APS5_VABI unknown_g8cM39EUZ6o_stub(void) {
    NotImplemented_nid_no_patch("sceSysmoduleLoadModule");
    return 0;
}

APS5_EXPORT("gfP0im5Z3g0", unknown_gfP0im5Z3g0_stub);
int APS5_VABI unknown_gfP0im5Z3g0_stub(void) {
    NotImplemented_nid_no_patch("ldiv");
    return 0;
}

APS5_EXPORT("gky0+oaNM4k", unknown_gky0_PLUS_oaNM4k_stub);
int APS5_VABI unknown_gky0_PLUS_oaNM4k_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlInit");
    return 0;
}

APS5_EXPORT("h3YURzXGSVQ", unknown_h3YURzXGSVQ_stub);
int APS5_VABI unknown_h3YURzXGSVQ_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataSetSaveDataMemory");
    return 0;
}

APS5_EXPORT("hdm0YfMa7TQ", unknown_hdm0YfMa7TQ_stub);
int APS5_VABI unknown_hdm0YfMa7TQ_stub(void) {
    NotImplemented_nid_no_patch("_Znam");
    return 0;
}

APS5_EXPORT("hqi8yMOCmG0", unknown_hqi8yMOCmG0_stub);
int APS5_VABI unknown_hqi8yMOCmG0_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8_LocinfoC1EPKc");
    return 0;
}

APS5_EXPORT("hv1luiJrqQM", unknown_hv1luiJrqQM_stub);
int APS5_VABI unknown_hv1luiJrqQM_stub(void) {
    NotImplemented_nid_no_patch("scePadInit");
    return 0;
}

APS5_EXPORT("hx+LIg-1koI", unknown_hx_PLUS_LIg_MINUS_1koI_stub);
int APS5_VABI unknown_hx_PLUS_LIg_MINUS_1koI_stub(void) {
    NotImplemented_nid_no_patch("sceNpSignalingDeleteContext");
    return 0;
}

APS5_EXPORT("i8UmXTSq7N4", unknown_i8UmXTSq7N4_stub);
int APS5_VABI unknown_i8UmXTSq7N4_stub(void) {
    NotImplemented_nid_no_patch("sceNpCmpNpId");
    return 0;
}

APS5_EXPORT("iCO804ZgzdA", unknown_iCO804ZgzdA_stub);
int APS5_VABI unknown_iCO804ZgzdA_stub(void) {
    NotImplemented_nid_no_patch("sceGnmValidateCommandBuffers");
    return 0;
}

APS5_EXPORT("iMp8QpE+XO4", unknown_iMp8QpE_PLUS_XO4_stub);
int APS5_VABI unknown_iMp8QpE_PLUS_XO4_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexattrSettype");
    return 0;
}

APS5_EXPORT("iQr9UxPHUFs", unknown_iQr9UxPHUFs_stub);
int APS5_VABI unknown_iQr9UxPHUFs_stub(void) {
    NotImplemented_nid_no_patch("sceNpLookupCreateRequest");
    return 0;
}

APS5_EXPORT("iQw3iQPhvUQ", unknown_iQw3iQPhvUQ_stub);
int APS5_VABI unknown_iQw3iQPhvUQ_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlCheckCallback");
    return 0;
}

APS5_EXPORT("iU0z6SdUNbI", fmin_nid_postfix);
APS5_EXPORT("iWQWrwiSt8A", unknown_iWQWrwiSt8A_stub);
int APS5_VABI unknown_iWQWrwiSt8A_stub(void) {
    NotImplemented_nid_no_patch("sceNetHtons");
    return 0;
}

APS5_EXPORT("j2AIqSqJP0w", unknown_j2AIqSqJP0w_stub);
int APS5_VABI unknown_j2AIqSqJP0w_stub(void) {
    NotImplemented_nid_no_patch("sceKernelGetdents");
    return 0;
}

APS5_EXPORT("j3YMu1MVNNo", unknown_j3YMu1MVNNo_stub);
int APS5_VABI unknown_j3YMu1MVNNo_stub(void) {
    NotImplemented_nid_no_patch("sceUserServiceInitialize");
    return 0;
}

APS5_EXPORT("jjjRS7l1MPM", unknown_jjjRS7l1MPM_stub);
int APS5_VABI unknown_jjjRS7l1MPM_stub(void) {
    NotImplemented_nid_no_patch("_FLog");
    return 0;
}

APS5_EXPORT("jktww3yJXnc", unknown_jktww3yJXnc_stub);
int APS5_VABI unknown_jktww3yJXnc_stub(void) {
    NotImplemented_nid_no_patch("sceNpBandwidthTestInitStart");
    return 0;
}

APS5_EXPORT("jr52f45OlWg", unknown_jr52f45OlWg_stub);
int APS5_VABI unknown_jr52f45OlWg_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutCursorSetHotSpot");
    return 0;
}

APS5_EXPORT("k210oKgP80Y", unknown_k210oKgP80Y_stub);
int APS5_VABI unknown_k210oKgP80Y_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiGetHttpStatusCode");
    return 0;
}

APS5_EXPORT("kALvdgEv5ME", unknown_kALvdgEv5ME_stub);
int APS5_VABI unknown_kALvdgEv5ME_stub(void) {
    NotImplemented_nid_no_patch("_Locksyslock");
    return 0;
}

APS5_EXPORT("kBwCPsYX-m4", unknown_kBwCPsYX_MINUS_m4_stub);
int APS5_VABI unknown_kBwCPsYX_MINUS_m4_stub(void) {
    NotImplemented_nid_no_patch("sceKernelFstat");
    return 0;
}

APS5_EXPORT("kDh-NfxgMtE", unknown_kDh_MINUS_NfxgMtE_stub);
int APS5_VABI unknown_kDh_MINUS_NfxgMtE_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondSignal");
    return 0;
}

APS5_EXPORT("kHg45qPC6f0", strncat_nid_postfix);
APS5_EXPORT("kJQJE0uKm5w", unknown_kJQJE0uKm5w_stub);
int APS5_VABI unknown_kJQJE0uKm5w_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiRegisterServicePushEventCallback");
    return 0;
}

APS5_EXPORT("kVbL4hL3K7w", unknown_kVbL4hL3K7w_stub);
int APS5_VABI unknown_kVbL4hL3K7w_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiSendRequest");
    return 0;
}

APS5_EXPORT("kxXCvcat1cM", unknown_kxXCvcat1cM_stub);
int APS5_VABI unknown_kxXCvcat1cM_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8ios_base4InitD1Ev");
    return 0;
}

APS5_EXPORT("lDqxaY1UbEo", unknown_lDqxaY1UbEo_stub);
int APS5_VABI unknown_lDqxaY1UbEo_stub(void) {
    NotImplemented_nid_no_patch("sceMsgDialogInitialize");
    return 0;
}

APS5_EXPORT("lLMT9vJAck0", unknown_lLMT9vJAck0_stub);
int APS5_VABI unknown_lLMT9vJAck0_stub(void) {
    NotImplemented_nid_no_patch("clock_gettime");
    return 0;
}

APS5_EXPORT("lbB+UlZqVG0", fread_nid_postfix);
APS5_EXPORT("m-I92Ab50W8", unknown_m_MINUS_I92Ab50W8_stub);
int APS5_VABI unknown_m_MINUS_I92Ab50W8_stub(void) {
    NotImplemented_nid_no_patch("sceNpCommerceDialogTerminate");
    return 0;
}

APS5_EXPORT("m0uW+8pFyaw", unknown_m0uW_PLUS_8pFyaw_stub);
int APS5_VABI unknown_m0uW_PLUS_8pFyaw_stub(void) {
    NotImplemented_nid_no_patch("scePngDecCreate");
    return 0;
}

APS5_EXPORT("m1DfNRstkSQ", unknown_m1DfNRstkSQ_stub);
int APS5_VABI unknown_m1DfNRstkSQ_stub(void) {
    NotImplemented_nid_no_patch("sceNpScorePollAsync");
    return 0;
}

APS5_EXPORT("meEjIdbjAA0", unknown_meEjIdbjAA0_stub);
int APS5_VABI unknown_meEjIdbjAA0_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2SetUserInfo");
    return 0;
}

APS5_EXPORT("mjjTXh+NHWY", unknown_mjjTXh_PLUS_NHWY_stub);
int APS5_VABI unknown_mjjTXh_PLUS_NHWY_stub(void) {
    NotImplemented_nid_no_patch("sceNpUnregisterStateCallback");
    return 0;
}

APS5_EXPORT("mnufPlYbnN0", unknown_mnufPlYbnN0_stub);
int APS5_VABI unknown_mnufPlYbnN0_stub(void) {
    NotImplemented_nid_no_patch("_FDtest");
    return 0;
}

APS5_EXPORT("naInUjYt3so", unknown_naInUjYt3so_stub);
int APS5_VABI unknown_naInUjYt3so_stub(void) {
    NotImplemented_nid_no_patch("sceKernelRmdir");
    return 0;
}

APS5_EXPORT("oVkZ8W8-Q8A", unknown_oVkZ8W8_MINUS_Q8A_stub);
int APS5_VABI unknown_oVkZ8W8_MINUS_Q8A_stub(void) {
    NotImplemented_nid_no_patch("strtok");
    return 0;
}

APS5_EXPORT("ob5xAW4ln-0", strchr_nid_postfix);
APS5_EXPORT("oib76F-12fk", unknown_oib76F_MINUS_12fk_stub);
int APS5_VABI unknown_oib76F_MINUS_12fk_stub(void) {
    NotImplemented_nid_no_patch("sceKernelLseek");
    return 0;
}

APS5_EXPORT("onNY9Byn-W8", unknown_onNY9Byn_MINUS_W8_stub);
int APS5_VABI unknown_onNY9Byn_MINUS_W8_stub(void) {
    NotImplemented_nid_no_patch("scePthreadJoin");
    return 0;
}

APS5_EXPORT("opDpl74pi2E", unknown_opDpl74pi2E_stub);
int APS5_VABI unknown_opDpl74pi2E_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2SendRoomChatMessage");
    return 0;
}

APS5_EXPORT("or0e885BlXo", unknown_or0e885BlXo_stub);
int APS5_VABI unknown_or0e885BlXo_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiUtilityParseNpId");
    return 0;
}

APS5_EXPORT("ozMAr28BwSY", unknown_ozMAr28BwSY_stub);
int APS5_VABI unknown_ozMAr28BwSY_stub(void) {
    NotImplemented_nid_no_patch("_ZSt14_Xout_of_rangePKc");
    return 0;
}

APS5_EXPORT("p-o74CnoNzY", unknown_p_MINUS_o74CnoNzY_stub);
int APS5_VABI unknown_p_MINUS_o74CnoNzY_stub(void) {
    NotImplemented_nid_no_patch("sceNpGetNpId");
    return 0;
}

APS5_EXPORT("p6LrHjIQMdk", unknown_p6LrHjIQMdk_stub);
int APS5_VABI unknown_p6LrHjIQMdk_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8_LocinfoD1Ev");
    return 0;
}

APS5_EXPORT("pKwslsMUmSk", fmod_nid_postfix);
APS5_EXPORT("pLr1fEQS1z8", unknown_pLr1fEQS1z8_stub);
int APS5_VABI unknown_pLr1fEQS1z8_stub(void) {
    NotImplemented_nid_no_patch("sceNpBandwidthTestShutdown");
    return 0;
}

APS5_EXPORT("pO96TwzOm5E", unknown_pO96TwzOm5E_stub);
int APS5_VABI unknown_pO96TwzOm5E_stub(void) {
    NotImplemented_nid_no_patch("sceKernelGetDirectMemorySize");
    return 0;
}

APS5_EXPORT("pTvAKV1iQkE", unknown_pTvAKV1iQkE_stub);
int APS5_VABI unknown_pTvAKV1iQkE_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookDeleteRequest");
    return 0;
}

APS5_EXPORT("pXvbDfchu6k", strncasecmp_nid_postfix);
APS5_EXPORT("pZ9WXcClPO8", unknown_pZ9WXcClPO8_stub);
int APS5_VABI unknown_pZ9WXcClPO8_stub(void) {
    NotImplemented_nid_no_patch("_ZTVN10__cxxabiv120__si_class_type_infoE");
    return 0;
}

APS5_EXPORT("q+9E0X3aWpU", unknown_q_PLUS_9E0X3aWpU_stub);
int APS5_VABI unknown_q_PLUS_9E0X3aWpU_stub(void) {
    NotImplemented_nid_no_patch("_Stoull");
    return 0;
}

APS5_EXPORT("q0F6yS-rCms", strcspn_nid_postfix);
APS5_EXPORT("qK4o2656W4w", unknown_qK4o2656W4w_stub);
int APS5_VABI unknown_qK4o2656W4w_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiUnregisterPushEventCallback");
    return 0;
}

APS5_EXPORT("qYhnoevd9bI", unknown_qYhnoevd9bI_stub);
int APS5_VABI unknown_qYhnoevd9bI_stub(void) {
    NotImplemented_nid_no_patch("_ZSt9terminatev");
    return 0;
}

APS5_EXPORT("qe7oZ+v4PWA", unknown_qe7oZ_PLUS_v4PWA_stub);
int APS5_VABI unknown_qe7oZ_PLUS_v4PWA_stub(void) {
    NotImplemented_nid_no_patch("sceHttpDeleteRequest");
    return 0;
}

APS5_EXPORT("qeF-q5KDtAc", unknown_qeF_MINUS_q5KDtAc_stub);
int APS5_VABI unknown_qeF_MINUS_q5KDtAc_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2GetUserInfoList");
    return 0;
}

APS5_EXPORT("qgxDBjorUxs", unknown_qgxDBjorUxs_stub);
int APS5_VABI unknown_qgxDBjorUxs_stub(void) {
    NotImplemented_nid_no_patch("sceHttpCreateConnectionWithURL");
    return 0;
}

APS5_EXPORT("qqUVGDgQBm0", unknown_qqUVGDgQBm0_stub);
int APS5_VABI unknown_qqUVGDgQBm0_stub(void) {
    NotImplemented_nid_no_patch("sceNpTrophyGetTrophyInfo");
    return 0;
}

APS5_EXPORT("r42bWcQbtZY", unknown_r42bWcQbtZY_stub);
int APS5_VABI unknown_r42bWcQbtZY_stub(void) {
    NotImplemented_nid_no_patch("sceNpCommerceDialogGetResult");
    return 0;
}

APS5_EXPORT("r9BgI0PfJZg", unknown_r9BgI0PfJZg_stub);
int APS5_VABI unknown_r9BgI0PfJZg_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterCreateTitleCtx");
    return 0;
}

APS5_EXPORT("rAOOqDAxBIk", unknown_rAOOqDAxBIk_stub);
int APS5_VABI unknown_rAOOqDAxBIk_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterAbortRequest");
    return 0;
}

APS5_EXPORT("rPo6tV8D9bM", unknown_rPo6tV8D9bM_stub);
int APS5_VABI unknown_rPo6tV8D9bM_stub(void) {
    NotImplemented_nid_no_patch("sceSystemServiceGetStatus");
    return 0;
}

APS5_EXPORT("rQFVBXp-Cxg", fseek_nid_postfix);
APS5_EXPORT("rShmqXHwoQE", unknown_rShmqXHwoQE_stub);
int APS5_VABI unknown_rShmqXHwoQE_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreGetRankingByRangeAsync");
    return 0;
}

APS5_EXPORT("rTXw65xmLIA", unknown_rTXw65xmLIA_stub);
int APS5_VABI unknown_rTXw65xmLIA_stub(void) {
    NotImplemented_nid_no_patch("sceKernelAllocateDirectMemory");
    return 0;
}

APS5_EXPORT("rcQCUr0EaRU", unknown_rcQCUr0EaRU_stub);
int APS5_VABI unknown_rcQCUr0EaRU_stub(void) {
    NotImplemented_nid_no_patch("_Getptoupper");
    return 0;
}

APS5_EXPORT("ryUxD-60bKM", unknown_ryUxD_MINUS_60bKM_stub);
int APS5_VABI unknown_ryUxD_MINUS_60bKM_stub(void) {
    NotImplemented_nid_no_patch("_ZnwmRKSt9nothrow_t");
    return 0;
}

APS5_EXPORT("s1--uE9mBFw", unknown_s1_MINUS__MINUS_uE9mBFw_stub);
int APS5_VABI unknown_s1_MINUS__MINUS_uE9mBFw_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutClose");
    return 0;
}

APS5_EXPORT("s4UEa5iBJdc", unknown_s4UEa5iBJdc_stub);
int APS5_VABI unknown_s4UEa5iBJdc_stub(void) {
    NotImplemented_nid_no_patch("sceNpInGameMessageCreateHandle");
    return 0;
}

APS5_EXPORT("s9e3+YpRnzw", unknown_s9e3_PLUS_YpRnzw_stub);
int APS5_VABI unknown_s9e3_PLUS_YpRnzw_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataDialogInitialize");
    return 0;
}

APS5_EXPORT("sIFx734+xys", unknown_sIFx734_PLUS_xys_stub);
int APS5_VABI unknown_sIFx734_PLUS_xys_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiCreateServicePushEventFilter");
    return 0;
}

APS5_EXPORT("sJptZwvs1is", unknown_sJptZwvs1is_stub);
int APS5_VABI unknown_sJptZwvs1is_stub(void) {
    NotImplemented_nid_no_patch("sceGameCustomDataDialogGetResult");
    return 0;
}

APS5_EXPORT("sUP1hBaouOw", unknown_sUP1hBaouOw_stub);
int APS5_VABI unknown_sUP1hBaouOw_stub(void) {
    NotImplemented_nid_no_patch("_Getpctype");
    return 0;
}

APS5_EXPORT("smWEktiyyG0", unknown_smWEktiyyG0_stub);
int APS5_VABI unknown_smWEktiyyG0_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexattrDestroy");
    return 0;
}

APS5_EXPORT("sqWytnhYdEg", unknown_sqWytnhYdEg_stub);
int APS5_VABI unknown_sqWytnhYdEg_stub(void) {
    NotImplemented_nid_no_patch("_ZNSt8ios_base4InitC1Ev");
    return 0;
}

APS5_EXPORT("t0P5z5yuFPA", unknown_t0P5z5yuFPA_stub);
int APS5_VABI unknown_t0P5z5yuFPA_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterDeleteTitleCtx");
    return 0;
}

APS5_EXPORT("tQIo+GIPklo", unknown_tQIo_PLUS_GIPklo_stub);
int APS5_VABI unknown_tQIo_PLUS_GIPklo_stub(void) {
    NotImplemented_nid_no_patch("_ZSt14_Xlength_errorPKc");
    return 0;
}

APS5_EXPORT("tdQArULbNQk", unknown_tdQArULbNQk_stub);
int APS5_VABI unknown_tdQArULbNQk_stub(void) {
    NotImplemented_nid_no_patch("sceNpSnsFacebookDialogInitialize");
    return 0;
}

APS5_EXPORT("tn3VlD0hG60", unknown_tn3VlD0hG60_stub);
int APS5_VABI unknown_tn3VlD0hG60_stub(void) {
    NotImplemented_nid_no_patch("scePthreadMutexUnlock");
    return 0;
}

APS5_EXPORT("twVupeaYYrk", unknown_twVupeaYYrk_stub);
int APS5_VABI unknown_twVupeaYYrk_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2SignalingGetConnectionInfo");
    return 0;
}

APS5_EXPORT("u-9bhWQApq8", unknown_u_MINUS_9bhWQApq8_stub);
int APS5_VABI unknown_u_MINUS_9bhWQApq8_stub(void) {
    NotImplemented_nid_no_patch("sceVideoOutCursorSetImageAddress");
    return 0;
}

APS5_EXPORT("uBESzz4CQws", unknown_uBESzz4CQws_stub);
int APS5_VABI unknown_uBESzz4CQws_stub(void) {
    NotImplemented_nid_no_patch("sceNpMatching2RegisterRoomMessageCallback");
    return 0;
}

APS5_EXPORT("uBPlr0lbuiI", unknown_uBPlr0lbuiI_stub);
int APS5_VABI unknown_uBPlr0lbuiI_stub(void) {
    NotImplemented_nid_no_patch("sceNetCtlGetState");
    return 0;
}

APS5_EXPORT("uFxVYJEkcmc", unknown_uFxVYJEkcmc_stub);
int APS5_VABI unknown_uFxVYJEkcmc_stub(void) {
    NotImplemented_nid_no_patch("sceNpTusGetMultiSlotVariableVUser");
    return 0;
}

APS5_EXPORT("uoUpLGNkygk", unknown_uoUpLGNkygk_stub);
int APS5_VABI unknown_uoUpLGNkygk_stub(void) {
    NotImplemented_nid_no_patch("sceCommonDialogInitialize");
    return 0;
}

APS5_EXPORT("uodLYyUip20", fclose_nid_postfix);
APS5_EXPORT("ur5SShyG0dk", unknown_ur5SShyG0dk_stub);
int APS5_VABI unknown_ur5SShyG0dk_stub(void) {
    NotImplemented_nid_no_patch("sceNpWordFilterPollAsync");
    return 0;
}

APS5_EXPORT("v7AAAMo0Lz4", unknown_v7AAAMo0Lz4_stub);
int APS5_VABI unknown_v7AAAMo0Lz4_stub(void) {
    NotImplemented_nid_no_patch("sceSaveDataSetupSaveDataMemory");
    return 0;
}

APS5_EXPORT("vNe1w4diLCs", unknown_vNe1w4diLCs_stub);
int APS5_VABI unknown_vNe1w4diLCs_stub(void) {
    NotImplemented_nid_no_patch("__tls_get_addr");
    return 0;
}

APS5_EXPORT("vYWK2Pz8vGE", unknown_vYWK2Pz8vGE_stub);
int APS5_VABI unknown_vYWK2Pz8vGE_stub(void) {
    NotImplemented_nid_no_patch("_ZSt7_FiopenPKcNSt5_IosbIiE9_OpenmodeEi");
    return 0;
}

APS5_EXPORT("vZkmJmvqueY", unknown_vZkmJmvqueY_stub);
int APS5_VABI unknown_vZkmJmvqueY_stub(void) {
    NotImplemented_nid_no_patch("_Lockfilelock");
    return 0;
}

APS5_EXPORT("viiwFMaNamA", strstr_nid_postfix);
APS5_EXPORT("vkuuLfhnSZI", unknown_vkuuLfhnSZI_stub);
int APS5_VABI unknown_vkuuLfhnSZI_stub(void) {
    NotImplemented_nid_no_patch("__cxa_throw");
    return 0;
}

APS5_EXPORT("w3PdaSTSwGE", unknown_w3PdaSTSwGE_stub);
int APS5_VABI unknown_w3PdaSTSwGE_stub(void) {
    NotImplemented_nid_no_patch("sceAudioOutOutputs");
    return 0;
}

APS5_EXPORT("w4uMPmErD4I", unknown_w4uMPmErD4I_stub);
int APS5_VABI unknown_w4uMPmErD4I_stub(void) {
    NotImplemented_nid_no_patch("sceNpTrophyGetGroupIcon");
    return 0;
}

APS5_EXPORT("wLlFkwG9UcQ", time_nid_postfix);
APS5_EXPORT("wTUwGfspKic", unknown_wTUwGfspKic_stub);
int APS5_VABI unknown_wTUwGfspKic_stub(void) {
    NotImplemented_nid_no_patch("sceNpTrophyGetGroupInfo");
    return 0;
}

APS5_EXPORT("waPcxYiR3WA", unknown_waPcxYiR3WA_stub);
int APS5_VABI unknown_waPcxYiR3WA_stub(void) {
    NotImplemented_nid_no_patch("scePthreadCondattrDestroy");
    return 0;
}

APS5_EXPORT("weDug8QD-lE", atanf_nid_postfix);
APS5_EXPORT("wiR+rIcbnlc", unknown_wiR_PLUS_rIcbnlc_stub);
int APS5_VABI unknown_wiR_PLUS_rIcbnlc_stub(void) {
    NotImplemented_nid_no_patch("_ZSt4_Fpz");
    return 0;
}

APS5_EXPORT("wuAQt-j+p4o", exp2f_nid_postfix);
APS5_EXPORT("xP45eIntEis", unknown_xP45eIntEis_stub);
int APS5_VABI unknown_xP45eIntEis_stub(void) {
    NotImplemented_nid_no_patch("sceFiosFHStatSync");
    return 0;
}

APS5_EXPORT("xReSebwKApA", unknown_xReSebwKApA_stub);
int APS5_VABI unknown_xReSebwKApA_stub(void) {
    NotImplemented_nid_no_patch("sceFiosFHSeek");
    return 0;
}

APS5_EXPORT("xeTLfxVIQO4", unknown_xeTLfxVIQO4_stub);
int APS5_VABI unknown_xeTLfxVIQO4_stub(void) {
    NotImplemented_nid_no_patch("sceRazorCaptureCommandBuffersOnlyImmediate");
    return 0;
}

APS5_EXPORT("xeYO4u7uyJ0", fopen_nid_postfix);
APS5_EXPORT("xk0AcarP3V4", unknown_xk0AcarP3V4_stub);
int APS5_VABI unknown_xk0AcarP3V4_stub(void) {
    NotImplemented_nid_no_patch("scePadOpen");
    return 0;
}

APS5_EXPORT("xtbb-2f703A", unknown_xtbb_MINUS_2f703A_stub);
int APS5_VABI unknown_xtbb_MINUS_2f703A_stub(void) {
    NotImplemented_nid_no_patch("sceGameCustomDataDialogInitialize");
    return 0;
}

APS5_EXPORT("yH17Q6NWtVg", unknown_yH17Q6NWtVg_stub);
int APS5_VABI unknown_yH17Q6NWtVg_stub(void) {
    NotImplemented_nid_no_patch("sceUserServiceGetEvent");
    return 0;
}

APS5_EXPORT("z+P+xCnWLBk", unknown_z_PLUS_P_PLUS_xCnWLBk_stub);
int APS5_VABI unknown_z_PLUS_P_PLUS_xCnWLBk_stub(void) {
    NotImplemented_nid_no_patch("_ZdlPv");
    return 0;
}

APS5_EXPORT("zE+R6Rcx3W0", unknown_zE_PLUS_R6Rcx3W0_stub);
int APS5_VABI unknown_zE_PLUS_R6Rcx3W0_stub(void) {
    NotImplemented_nid_no_patch("sceNpWebApiDeletePushEventFilter");
    return 0;
}

APS5_EXPORT("zS94yyJRSUs", unknown_zS94yyJRSUs_stub);
int APS5_VABI unknown_zS94yyJRSUs_stub(void) {
    NotImplemented_nid_no_patch("_Getpwcstate");
    return 0;
}

APS5_EXPORT("zT0XBtgtOSI", unknown_zT0XBtgtOSI_stub);
int APS5_VABI unknown_zT0XBtgtOSI_stub(void) {
    NotImplemented_nid_no_patch("sceNpScoreRecordScore");
    return 0;
}

APS5_EXPORT("zXCi78bYrEI", unknown_zXCi78bYrEI_stub);
int APS5_VABI unknown_zXCi78bYrEI_stub(void) {
    NotImplemented_nid_no_patch("_Log");
    return 0;
}

APS5_EXPORT("zr094EQ39Ww", unknown_zr094EQ39Ww_stub);
int APS5_VABI unknown_zr094EQ39Ww_stub(void) {
    NotImplemented_nid_no_patch("__cxa_pure_virtual");
    return 0;
}

