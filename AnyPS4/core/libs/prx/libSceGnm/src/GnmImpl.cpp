#include "prx/libSceGnm/include/Gnm.hpp"
#include "prx/libc/include/General.hpp"
#include "prx/libc/include/GuestArena.hpp"
#include "prx/libSceVideoOut/include/VideoOutWindow.hpp"
#include "prx/libSceVideoOut/include/VideoOutDriver.hpp"

#include <unordered_map>

namespace sce { namespace Gnm {

// Resource management: map PS4 GPU addresses to Vulkan resources
static std::unordered_map<uint64_t, Buffer*>   g_bufferMap;
static std::unordered_map<uint64_t, Texture*>  g_textureMap;
static std::unordered_map<uint64_t, Shader*>   g_shaderMap;
static std::unordered_map<uint64_t, Sampler*>  g_samplerMap;

Buffer* FindBufferByGpuAddr(uint64_t gpuAddr) {
    auto it = g_bufferMap.find(gpuAddr);
    return it != g_bufferMap.end() ? it->second : nullptr;
}
Texture* FindTextureByGpuAddr(uint64_t gpuAddr) {
    auto it = g_textureMap.find(gpuAddr);
    return it != g_textureMap.end() ? it->second : nullptr;
}
Shader* FindShaderByGpuAddr(uint64_t gpuAddr) {
    auto it = g_shaderMap.find(gpuAddr);
    return it != g_shaderMap.end() ? it->second : nullptr;
}
void RegisterBuffer(Buffer* buf) {
    if (buf && buf->gpuAddress != 0) g_bufferMap[buf->gpuAddress] = buf;
}
void RegisterTexture(Texture* tex) {
    if (tex && tex->gpuAddress != 0) g_textureMap[tex->gpuAddress] = tex;
}
void RegisterShader(Shader* sh) {
    if (sh && sh->shaderPtr) g_shaderMap[reinterpret_cast<uint64_t>(sh->shaderPtr)] = sh;
}

// Read guest memory at a GPU address using GuestArena
static const uint8_t* ReadGuestMemory(uint64_t gpuAddr, uint64_t size) {
    // Use GuestArenaResidentSpan to get a host-accessible pointer for guest memory
    std::uintptr_t start = 0, end = 0;
    if (!GuestArena::GuestArenaResidentSpan_nid_postfix(static_cast<std::uintptr_t>(gpuAddr), size, &start, &end)) {
        APS5_LOG_OUT("[GNM] GuestArenaResidentSpan failed for addr=0x%llX size=%llu\n",
                     (unsigned long long)gpuAddr, (unsigned long long)size);
        return nullptr;
    }
    return reinterpret_cast<const uint8_t*>(start);
}

}} // namespace sce::Gnm

#include "prx/libSceGnm/src/GnmVulkan.cpp"

extern "C" {

APS5_EXPORT("xbxNatawohc", sceGnmSubmitAndFlipCommandBuffers_stub);
APS5_EXPORT("1qXLHIpROPE", sceGnmInsertWaitFlipDone_stub);
APS5_EXPORT("gAhCn6UiU4Y", sceGnmSetVsShader_stub);
APS5_EXPORT("5uFKckiJYRM", sceGnmSetPsShader350_stub);
APS5_EXPORT("UJwNuMBcUAk", sceGnmSetGsShader_stub);
APS5_EXPORT("VJNjFtqiF5w", sceGnmSetHsShader_stub);
APS5_EXPORT("nvEwfYAImTs", sceGnmRegisterResource_stub);
APS5_EXPORT("HlTPoZ-oY7Y", sceGnmDrawIndex_stub);
APS5_EXPORT("GGsn7jMTxw4", sceGnmDrawIndexAuto_stub);
APS5_EXPORT("zwY0YV91TTI", sceGnmSubmitCommandBuffers_stub);
APS5_EXPORT("b0xyllnVY-I", sceGnmAddEqEvent_stub);
APS5_EXPORT("yb2cRhagD1I", sceGnmDrawInitDefaultHardwareState350_stub);
APS5_EXPORT("yvZ73uQUqrk", sceGnmSubmitDone_stub);
APS5_EXPORT("V31V01UiScY", sceGnmUpdateVsShader_stub);
APS5_EXPORT("mLVL7N7BVBg", sceGnmUpdatePsShader350_stub);

static sce::Gnm::GlobalState& gnmState() {
    return sce::Gnm::GetGlobalState();
}

// PS4 sceGnmSubmitAndFlipCommandBuffers actual signature:
//   int sceGnmSubmitAndFlipCommandBuffers(
//       uint32_t  count,
//       void**    dcbGpuAddrs,
//       uint32_t* dcbSizesInBytes,
//       void**    ccbGpuAddrs,
//       uint32_t* ccbSizesInBytes,
//       uint32_t  voHandle,
//       uint32_t  bufIndex,
//       uint32_t  flipMode,
//       int64_t   flipArg)
int APS5_VABI sceGnmSubmitAndFlipCommandBuffers_stub(
    uint32_t  count,
    void**    dcbGpuAddrs,
    uint32_t* dcbSizesInBytes,
    void**    ccbGpuAddrs,
    uint32_t* ccbSizesInBytes,
    uint32_t  voHandle,
    uint32_t  bufIndex,
    uint32_t  flipMode,
    int64_t   flipArg
) {
    // The VideoOutDriver::SubmitFlip() path is the correct pipeline:
    //   SubmitFlip -> sceAgcDriverSubmitDcb(FlipPacket)
    //              -> AgcDriver worker executes FlipPacket
    //              -> FlipRequest::GpuReady() queues into presentLoop
    //              -> presentLoop -> processFlip() -> triggerEvents(VIDEO_OUT_EVENT_FLIP)
    //              -> equeue notifies sceKernelWaitEqueue (render thread unblocked)
    //              -> job workers get signaled (game loop proceeds)
    //
    // Note: this is intentionally NOT doing a redundant Vulkan present here.
    // The VideoOutDriver's presentLoop handles the actual Vulkan presentation.
    // Previously this stub did its own raw Vulkan present and skipped SubmitFlip(),
    // which meant the flip event chain never fired, causing an infinite deadlock
    // after flip #2 when the game tried to reuse buffer 0.

    static int flip_counter = 0;
    if (flip_counter < 10 || (flip_counter % 300) == 0) {
        APS5_LOG_OUT("[GNM] sceGnmSubmitAndFlipCommandBuffers: count=%u handle=%u buf_idx=%u mode=%u arg=%lld (flip #%d)\n",
                     count, voHandle, bufIndex, flipMode, (long long)flipArg, flip_counter);
    }
    ++flip_counter;

    // ---- Critical: submit through the VideoOut flip event pipeline ----
    // This ensures VIDEO_OUT_EVENT_FLIP fires via processFlip() -> triggerEvents()
    // so sceKernelWaitEqueue returns and the game render loop continues.
    try {
        return VideoOutDriver::Get().SubmitFlip(
            static_cast<int>(voHandle),
            static_cast<int>(bufIndex),
            static_cast<int>(flipMode),
            flipArg
        );
    } catch (const std::exception& e) {
        APS5_LOG_OUT("[GNM] VideoOutDriver::SubmitFlip threw: %s\n", e.what());
        return -1;
    } catch (...) {
        APS5_LOG_OUT("[GNM] VideoOutDriver::SubmitFlip threw unknown exception\n", "");
        return -1;
    }
}

int APS5_VABI sceGnmInsertWaitFlipDone_stub(void) {
    auto& state = gnmState();
    if (!state.initialized) return 0;

    VkResult result = vkWaitForFences(state.device, 1, &state.inFlightFence, VK_TRUE, UINT64_MAX);
    if (result == VK_SUCCESS) {
        vkResetFences(state.device, 1, &state.inFlightFence);
        state.flipPending = false;
    }
    return 0;
}

int APS5_VABI sceGnmSetVsShader_stub(void* vsShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(vsShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = vsShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_VS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.vsShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] SetVsShader: ptr=%p\n", vsShaderPtr);
    return 0;
}

int APS5_VABI sceGnmSetPsShader350_stub(void* psShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(psShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = psShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_PS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.psShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] SetPsShader350: ptr=%p\n", psShaderPtr);
    return 0;
}

int APS5_VABI sceGnmSetGsShader_stub(void* gsShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(gsShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = gsShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_GS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.gsShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] SetGsShader: ptr=%p\n", gsShaderPtr);
    return 0;
}

int APS5_VABI sceGnmSetHsShader_stub(void* hsShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(hsShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = hsShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_HS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.hsShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] SetHsShader: ptr=%p\n", hsShaderPtr);
    return 0;
}

int APS5_VABI sceGnmRegisterResource_stub(void* resourcePtr, uint32_t resourceType, uint64_t gpuAddress, uint64_t size) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    if (resourceType == 0) {
        sce::Gnm::Buffer* buf = sce::Gnm::FindBufferByGpuAddr(gpuAddress);
        if (!buf) {
            buf = new sce::Gnm::Buffer();
            buf->gpuAddress = gpuAddress;
            buf->size = size;
            buf->type = static_cast<sce::Gnm::BufferType>(resourceType);
            buf->cpuAddress = resourcePtr;
            sce::Gnm::RegisterBuffer(buf);
        }
        APS5_LOG_OUT("[GNM] RegisterResource: buffer addr=0x%llX size=%llu type=%u\n",
                     (unsigned long long)gpuAddress, (unsigned long long)size, resourceType);
    } else if (resourceType == 1) {
        sce::Gnm::Texture* tex = sce::Gnm::FindTextureByGpuAddr(gpuAddress);
        if (!tex) {
            tex = new sce::Gnm::Texture();
            tex->gpuAddress = gpuAddress;
            tex->size = size;
            tex->type = static_cast<sce::Gnm::ResourceType>(resourceType);
            tex->cpuAddress = resourcePtr;
            sce::Gnm::RegisterTexture(tex);
        }
        APS5_LOG_OUT("[GNM] RegisterResource: texture addr=0x%llX size=%llu type=%u\n",
                     (unsigned long long)gpuAddress, (unsigned long long)size, resourceType);
    }
    return 0;
}

int APS5_VABI sceGnmDrawIndex_stub(uint32_t indexCount, uint32_t startIndex, uint32_t primCount) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    APS5_LOG_OUT("[GNM] DrawIndex: count=%u start=%u prims=%u\n",
                 indexCount, startIndex, primCount);
    return 0;
}

int APS5_VABI sceGnmDrawIndexAuto_stub(uint32_t indexCount) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    APS5_LOG_OUT("[GNM] DrawIndexAuto: count=%u\n", indexCount);
    return 0;
}

int APS5_VABI sceGnmSubmitCommandBuffers_stub(void* cmdBuffers, uint32_t numBuffers) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    APS5_LOG_OUT("[GNM] SubmitCommandBuffers: numBuffers=%u\n", numBuffers);
    return 0;
}

int APS5_VABI sceGnmAddEqEvent_stub(void) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    APS5_LOG_OUT("[GNM] AddEqEvent\n", "");
    return 0;
}

int APS5_VABI sceGnmSubmitDone_stub(void) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    APS5_LOG_OUT("[GNM] SubmitDone\n", "");
    return 0;
}

// Real PS4 signature: uint32_t sceGnmDrawInitDefaultHardwareState350(uint32_t* cmdbuf, uint32_t sizeInDwords)
// The game passes (cmdbuf_write_ptr, dwords_remaining) in RDI/RSI and uses the
// return value (dwords written) to advance its command-buffer write pointer:
//   retval = sceGnmDrawInitDefaultHardwareState350(cmdbuf, size);
//   write_ptr += retval * 4;
// HW_INIT_PACKET_SIZE matches what the game checks (≤ 0xFF dwords) before calling.
// We write PM4 NOP packets so the buffer contains valid (no-op) packets rather
// than uninitialised data, and return the dword count so the write pointer
// advances past the init area correctly.
static constexpr uint32_t HW_INIT_PACKET_SIZE_350 = 0xFEu; // 254 dwords, within the ≤0xFF guard

uint32_t APS5_VABI sceGnmDrawInitDefaultHardwareState350_stub(uint32_t* cmdbuf, uint32_t sizeInDwords) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    if (!cmdbuf || sizeInDwords < HW_INIT_PACKET_SIZE_350) return 0;
    // Write PM4 TYPE-3 NOP packets (header 0xFFFF1000 = type3, NOP opcode 0x10, count 0xFFFF)
    // into the first HW_INIT_PACKET_SIZE_350 dwords of the buffer so the buffer
    // contains valid packet data rather than zero or garbage.
    // A single PM4 NOP with count=N consumes N+2 dwords (1 header + N+1 payload/count).
    // We fill with two half-size NOPs to keep things simple.
    const uint32_t halfNop = HW_INIT_PACKET_SIZE_350 / 2;
    // PM4 type-3 header: bits[31:30]=11 (type3), bits[15:8]=opcode(0x10=NOP), bits[7:0]=count-1
    cmdbuf[0] = 0xC0000000u | (0x10u << 8) | ((halfNop - 2) & 0xFFu);
    for (uint32_t i = 1; i < halfNop; ++i) cmdbuf[i] = 0;
    cmdbuf[halfNop] = 0xC0000000u | (0x10u << 8) | ((HW_INIT_PACKET_SIZE_350 - halfNop - 2) & 0xFFu);
    for (uint32_t i = halfNop + 1; i < HW_INIT_PACKET_SIZE_350; ++i) cmdbuf[i] = 0;
    APS5_LOG_OUT("[GNM] DrawInitDefaultHardwareState350: cmdbuf=%p size=%u -> wrote %u dwords\n",
                 cmdbuf, sizeInDwords, HW_INIT_PACKET_SIZE_350);
    return HW_INIT_PACKET_SIZE_350;
}

int APS5_VABI sceGnmUpdateVsShader_stub(void* vsShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(vsShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = vsShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_VS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.vsShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] UpdateVsShader: ptr=%p\n", vsShaderPtr);
    return 0;
}

int APS5_VABI sceGnmUpdatePsShader350_stub(void* psShaderPtr) {
    auto& state = gnmState();
    if (!state.initialized) return 0;
    sce::Gnm::Shader* shader = sce::Gnm::FindShaderByGpuAddr(reinterpret_cast<uint64_t>(psShaderPtr));
    if (!shader) {
        shader = new sce::Gnm::Shader();
        shader->shaderPtr = psShaderPtr;
        shader->stage = sce::Gnm::SHADER_STAGE_PS;
        sce::Gnm::RegisterShader(shader);
    }
    state.drawContext.psShader = shader;
    sce::Gnm::CompileAndStoreShader(state, shader);
    APS5_LOG_OUT("[GNM] UpdatePsShader350: ptr=%p\n", psShaderPtr);
    return 0;
}

} // extern "C"