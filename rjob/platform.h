#ifndef _RJOB_PLATFORM_H_
#define _RJOB_PLATFORM_H_

#include "rjob/rjob.h"

#define RJ_USE_RELACY 1

#include <relacy/relacy.hpp> // Abstract into platform implementation.

#ifdef _MSC_VER
#define RJOB_THREADLOCAL __declspec(thread)
#else
#define RJOB_THREADLOCAL thread_local
#endif


#if RJ_USE_RELACY
#define Assert(cond, msg) RL_ASSERT((cond) && msg)
#else
#define Assert(cond, msg) assert((cond) && msg)
#endif


namespace rjob {
    namespace Platform {

        template<typename T>
        struct Atomic {};

        template<>
        struct Atomic<uint32> : rl::atomic<uint32> {};

        template<>
        struct Atomic<uint64> : rl::atomic<uint32> {};

        typedef void (*LaunchFn)(uintptr user);

        struct Thread {};

        struct Fiber {};

        Thread& LaunchThread(LaunchFn, uintptr user, uint32 stackSize, uint32 coreMask);
        Thread& CurrentThread();
        void SetThreadAffinity(Thread&, uint32);

        // Create a fiber that will begin with LaunchFn.
        Fiber& CreateFiber(LaunchFn, uintptr user, uint32 stackSize);
        // Convert the current thread into a Fiber, calling immediatlly into LaunchFn.
        Fiber& BeginFiber(LaunchFn, uintptr user);
        void DestroyFiber(Fiber&);
        void SwitchToFiber(Fiber&);
        void Yield();

        uint32 AtomicIncrement32(volatile uint32*);
        uint32 AtomicDecrement32(volatile uint32*);
    } // namespace Platform
} // namespace rjob

#endif //_RJOB_PLATFORM_H_
