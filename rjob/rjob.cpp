#include "rjob/rjob.h"
#include "rjob/platform.h"
#include "rjob/synchronization.h"

namespace rjob {
    const uint32 workerThreadCount = 8;
    const uint32 maxFibers = 512;
    const uint32 maxJobsPerQueue = 2048;
    const uint32 jobStackSize = 32 * 1024;
    const uint32 schedulerStackSize = 1 * 1024;

    struct Job {
        struct JobFiber* fiber;
        JobEntry entryFn;
        void* user;
    };

    struct RunQueue {
        Job jobs[maxJobsPerQueue];
    };

    struct WaitingJob {
        Job job;
        JobPriority priority;
        JobCounter waitCounter;
    };

    struct WaitQueue {
        WaitingJob jobs[maxJobsPerQueue * (uint32)JobPriority::PriorityCount];
    };

    struct JobFiber {
        Platform::Fiber fiber;
        Job runningJob;
    };

    struct JobSystem {
        RunQueue runQueues[(uint32)JobPriority::PriorityCount];
        WaitQueue waitQueue;

        Platform::Thread workerThreads[workerThreadCount];
        Platform::Fiber schedulerFibers[workerThreadCount];
        JobFiber fiberPool[maxFibers];

        volatile bool running;
        volatile uint32 runningWorkers;
    };

    JobSystem* jobSystem;

    // Always access via GetCurrentThreadIdx because compilers can optimize TLS access in a thread.
    RJOB_THREADLOCAL uint32 gCurrentThreadIdx;

    void FiberThread(uintptr fiberIdx) {
        while(true) {
            JobFiber* fiber = &jobSystem->fiberPool[fiberIdx];
            Job* job = &fiber->runningJob;
            job->entryFn(job->user);
            Platform::SwitchToFiber(jobSystem->schedulerFibers[rjob::GetCurrentThreadIndex()]);
        }
    }

    // We do scheduling in it's own fiber so that in theory, jobs will be able to pick their stack size.

    void ScheduleWork(uintptr threadIdx) {
        // TODO: Maybe convert to RVO based scheduler, to simplify re-entry.
        while(jobSystem->running) {
            // Deque Best Job
            Job job;
            JobFiber* fiber = job.fiber;
            if(fiber == nullptr) {
                // Find free fiber.
            }
            fiber->runningJob = job; // Redundant copy?
            Platform::SwitchToFiber(fiber->fiber);
        }
    }

    void WorkerStartup(uintptr threadIdx) {
        gCurrentThreadIdx = threadIdx;
        Platform::AtomicIncrement32(&jobSystem->runningWorkers);
        jobSystem->schedulerFibers[threadIdx] = Platform::BeginFiber(ScheduleWork, threadIdx);
        Platform::AtomicDecrement32(&jobSystem->runningWorkers);
    }

    static_assert(sizeof(JobSystem) <= rjob::GetRequiredMemory(), "Not enough memory for JobSystem");
    // This will trigger on any size change. Might mismatch based on config/platform. Would be nice to update
    // automatically based on linker output.
    static_assert(sizeof(JobSystem) == rjob::GetRequiredMemory(), "JobSystem does not match RequiredMemory");

    void Initialize(void* memory) {
        jobSystem = (JobSystem*)memory;
        for(uint32 i = 0; i < maxFibers; i++)
            jobSystem->fiberPool[i].fiber = Platform::CreateFiber(FiberThread, i, jobStackSize);
    }

    void Deinitialize() {
        while(jobSystem->runningWorkers)
            Platform::Yield();

        for(uint32 i = 0; i < maxFibers; i++)
            Platform::DestroyFiber(jobSystem->fiberPool[i].fiber);
    }

    void Startup(bool consumeCurrentThread) {
        jobSystem->running = true;
        uint32 i = 0;
        if(consumeCurrentThread) {
            i++;
        }
        for(; i < workerThreadCount; i++) {
            uint32 coreMask = 0x01 << i;
            jobSystem->workerThreads[i] = Platform::LaunchThread(WorkerStartup, i, schedulerStackSize, coreMask);
        }
        if(consumeCurrentThread) {
            jobSystem->workerThreads[0] = Platform::CurrentThread();
            Platform::SetThreadAffinity(jobSystem->workerThreads[0], 0x01);
            WorkerStartup(0);
        }
    }

    void Shutdown() {
        jobSystem->running = false;
    }

    uint32 GetCurrentThreadIndex() {
        return gCurrentThreadIdx;
    }

    // All deps are ready, so enqueue the jobs as ready.
    void JobReady(JobDesc& job, JobCounter finishCounter) {
        // else Choose runQueue (Based on priority and distribution)
        // Allocate Job on runQueue.
        // Copy job to currect queue.
        // Set as ready
    }

    void RunJob(JobDesc& job, JobCounter finishCounter /* = nullptr */) {
        RunJobs(&job, 1, finishCounter);
    }

    void RunJobs(JobDesc* jobs, uint32 count, JobCounter finishCounter /* = nullptr */) {
        for(uint32 i = 0; i < count; i++) {
            // Increment finish counter.
        }
        // If waiting, Alloc with freelist from WaitQueue
        for(uint32 i = 0; i < count; i++) {
            JobReady(jobs[i], finishCounter);
        }
    }
} // namespace rjob
