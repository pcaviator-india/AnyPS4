#include "prx/libkernel/Semaphore/include/Semaphore.hpp"
#include "prx/libkernel/Time/include/Time.hpp"
#include <chrono>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>

#ifdef _WIN32
#include <windows.h>
static inline unsigned long GetTid() {
    return static_cast<unsigned long>(GetCurrentThreadId());
}
#else
#include <unistd.h>
#include <sys/syscall.h>
static inline unsigned long GetTid() {
    return static_cast<unsigned long>(syscall(SYS_gettid));
}
#endif

thread_local KernelSema t_lastWaitedSema = nullptr;

extern "C" __declspec(dllexport) KernelSema KernelGetLastWaitedSema(void) {
    return t_lastWaitedSema;
}

KernelSemaPrivate::KernelSemaPrivate(std::int32_t initCount, std::int32_t maxCount, std::string name, bool isFifo)
 : name(std::move(name)), tokenCount(initCount), initCount(initCount), maxCount(maxCount), isFifo(isFifo) {
}

extern "C" {

int APS5_VABI sceKernelCreateSema(KernelSema* sem, const char* name, uint32_t attr, int init, int max, void* opt) {
 (void)opt;
 if (sem == nullptr || name == nullptr || attr > 2 || init < 0 || max <= 0 || init > max) {
  APS5_INVALID_ARG_EX;
 }

 *sem = new KernelSemaPrivate(init, max, std::string(name), attr == 1);
 std::printf("[SEMA CREATE] sem=%p name='%s' init=%d max=%d (TID=%lu)\n",
             (void*)*sem, name, init, max, GetTid());
 std::fflush(stdout);
 return KERNEL_SEMA_OK;
}

int APS5_VABI sceKernelPollSema(KernelSema sem, int need) {
 if (sem == nullptr || need <= 0) {
  APS5_INVALID_ARG_EX;
 }

 std::lock_guard<std::mutex> lock(sem->mutex);
 if (sem->tokenCount < need) {
  return SCE_KERNEL_ERROR_EBUSY;
 }
 sem->tokenCount -= need;
 return KERNEL_SEMA_OK;
}

int APS5_VABI sceKernelSignalSema(KernelSema sem, int count) {
 if (sem == nullptr || count < 0) {
  APS5_INVALID_ARG_EX;
 }

 std::lock_guard<std::mutex> lock(sem->mutex);
 if (count > sem->maxCount - sem->tokenCount) {
  return SCE_KERNEL_ERROR_EINVAL;
 }
 sem->tokenCount += count;
 sem->condition.NotifyAll();
 std::printf("[SEMA SIGNAL] sem=%p ('%s') count=%d new_tokens=%d waiters=%d (TID=%lu)\n",
             (void*)sem, sem->name.c_str(), count, sem->tokenCount, sem->waiterCount, GetTid());
 std::fflush(stdout);
 return KERNEL_SEMA_OK;
}

int APS5_VABI sceKernelWaitSema(KernelSema sem, int need, KernelUseconds* time) {
 if (sem == nullptr || need <= 0) {
  APS5_INVALID_ARG_EX;
 }

 const auto tid = GetTid();
 const bool hasTimeout = (time != nullptr);
 const uint64_t timeoutVal = hasTimeout ? *time : 0;
 t_lastWaitedSema = sem;

 std::unique_lock<std::mutex> lock(sem->mutex);
 const std::uint64_t generation = sem->cancelGeneration;
 ++sem->waiterCount;
 ++sem->cancelableCount;
 struct WaiterGuard {
  KernelSemaPrivate* sem;
  std::uint64_t generation;
  ~WaiterGuard() {
   --sem->waiterCount;
   if (sem->cancelGeneration == generation) {
    --sem->cancelableCount;
   }
   sem->condition.NotifyAll();
  }
 } waiterGuard{sem, generation};

 const auto waitStart = std::chrono::steady_clock::now();
 const auto traceWait = [&](bool timedOut) {
  KernelTraceWait_nid_postfix("sema", __builtin_return_address(0), static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - waitStart).count()), timedOut);
 };
 const auto released = [&] { return sem->tokenCount >= need || sem->deleted || sem->cancelGeneration != generation; };

 if (hasTimeout && timeoutVal >= 1000000) {
  std::printf("[SEMA WAIT_ENTER] sem=%p ('%s') need=%d tokens=%d waiters=%d timeout_sec=%.2f (TID=%lu)\n",
              (void*)sem, sem->name.c_str(), need, sem->tokenCount, sem->waiterCount, (double)timeoutVal / 1000000.0, tid);
  std::fflush(stdout);
 }

 if (time == nullptr) {
  sem->condition.Wait(lock, released);
  traceWait(false);
  if (sem->deleted) {
   return SCE_KERNEL_ERROR_EACCES;
  }
  if (sem->cancelGeneration != generation) {
   return SCE_KERNEL_ERROR_ECANCELED;
  }
  sem->tokenCount -= need;
  return KERNEL_SEMA_OK;
 }

 const std::uint64_t deadline = TimedWait::DeadlineNanos(*time);
 const bool acquired = sem->condition.WaitUntil(lock, deadline, released);
 *time = static_cast<KernelUseconds>(TimedWait::RemainingMicros(deadline));
 traceWait(!acquired);
 if (sem->deleted) {
  return SCE_KERNEL_ERROR_EACCES;
 }
 if (sem->cancelGeneration != generation) {
  return SCE_KERNEL_ERROR_ECANCELED;
 }
 if (!acquired) {
  std::printf("[SEMA TIMEOUT] sem=%p ('%s') need=%d tokens=%d waiters=%d (TID=%lu)\n",
              (void*)sem, sem->name.c_str(), need, sem->tokenCount, sem->waiterCount, tid);
  std::fflush(stdout);
  return SCE_KERNEL_ERROR_ETIMEDOUT;
 }
 sem->tokenCount -= need;
 if (timeoutVal >= 1000000) {
  std::printf("[SEMA ACQUIRED] sem=%p ('%s') need=%d remaining_tokens=%d (TID=%lu)\n",
              (void*)sem, sem->name.c_str(), need, sem->tokenCount, tid);
  std::fflush(stdout);
 }
 return KERNEL_SEMA_OK;
}

int APS5_VABI sceKernelCancelSema(KernelSema sem, int count, int* threads) {
 if (sem == nullptr) {
  APS5_INVALID_ARG_EX;
 }

 std::lock_guard<std::mutex> lock(sem->mutex);
 if (count > sem->maxCount) {
  return SCE_KERNEL_ERROR_EINVAL;
 }
 if (threads != nullptr) {
  *threads = sem->cancelableCount;
 }
 sem->tokenCount = count < 0 ? sem->initCount : count;
 sem->cancelableCount = 0;
 ++sem->cancelGeneration;
 sem->condition.NotifyAll();
 return KERNEL_SEMA_OK;
}

int APS5_VABI sceKernelDeleteSema(KernelSema sem) {
 if (sem == nullptr) {
  APS5_INVALID_ARG_EX;
 }

 std::unique_lock<std::mutex> lock(sem->mutex);
 sem->deleted = true;
 sem->condition.NotifyAll();
 sem->condition.Wait(lock, [&] { return sem->waiterCount == 0; });
 lock.unlock();
 delete sem;
 return KERNEL_SEMA_OK;
}

}
