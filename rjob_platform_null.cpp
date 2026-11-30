// Just to get the compilation to work.
#include "rjob_platform.h"

namespace rjob::Platform {
    Thread tmpThread;
    Fiber tmpFiber;
    Thread& LaunchThread(LaunchFn, uintptr usr, uint32 stackSize, uint32 coreMask) {
        return tmpThread;
    }
    Thread& CurrentThread() {
        return tmpThread;
    }
    void SetThreadAffinity(Thread&, uint32) {}
    Fiber& CreateFiber(LaunchFn, uintptr user, uint32 stackSize) {
        return tmpFiber;
    }
    Fiber& BeginFiber(LaunchFn, uintptr user) {
        return tmpFiber;
    }
    void DestroyFiber(Fiber&) {}
    void SwitchToFiber(Fiber&) {}
    void Yield() {}

    uint32 AtomicIncrement32(volatile uint32*) {
        return 0;
    }
    uint32 AtomicDecrement32(volatile uint32*) {
        return 0;
    }
} // namespace rjob::Platform