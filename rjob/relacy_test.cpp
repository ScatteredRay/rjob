#include <doctest.h>
#include <relacy/relacy.hpp>

#include "rjob/rjob.h"
#include "rjob/platform.h"
#include "rjob/synchronization.h"

template <uint32 numProducers, uint32 numConsumers, uint32 numItems, uint32 maxItems>
struct AtomicRingBufferTest : rl::test_suite<AtomicRingBufferTest<numProducers, numConsumers, numItems, maxItems>, numProducers + numConsumers> {
    rjob::AtomicRingBuffer<rl::var<uint32>, maxItems> ringBuffer;

    void before() {
    }

    void thread(unsigned index) {
        if(index < numProducers) {
            for(uint32 i = 0; i < numItems; i++) {
                rl::var<uint32> value = 8;
                ringBuffer.Push(value);
            }
        }
        else {
            for(uint32 i = 0; i < numItems; i++) {
                rl::var<uint32> value = 0;
                int tries = 0;
                do {
                    Assert(value($) == 0, "Value set without success");
                }
                while(!ringBuffer.TryPop(value) && tries++ < 1000);
                if(tries < 1000) {
                    Assert(value($) == 8, "Popped incorrect value");
                }
                else {
                    Assert(false, "Retry timeout");
                }
            }
        }
    }

    void after() {
        Assert(ringBuffer.IsEmpty(), "Terminated with items still enqueued");
    }
};

// Move to test.cpp
struct AtomicRingBufferLinearTest : rl::test_suite<AtomicRingBufferLinearTest, 1> {
    void before() {
    }

    void thread(unsigned index) {
        rjob::AtomicRingBuffer<rl::var<uint32>, 5> ringBuffer;
        rl::var<uint32> value = 5;
        ringBuffer.Push(value);
        value($) = 0;
        Assert(ringBuffer.TryPop(value), "");
        Assert(value($) == 5, "");
    }

    void after() {
    }
};
TEST_CASE("AtomicRingBuffer linear test") {
    //CHECK(rl::simulate<AtomicRingBufferLinearTest>()); // Fails spurious on weak, move to non relacy test
}

TEST_CASE("AtomicRingBuffer relacy test") {
    CHECK(rl::simulate<AtomicRingBufferTest<1, 1, 1, 10>>());
    CHECK(rl::simulate<AtomicRingBufferTest<1, 1, 5, 10>>());
    CHECK(rl::simulate<AtomicRingBufferTest<2, 2, 5, 10>>());
    rl::test_params params;
    params.execution_depth_limit = 3000;
    CHECK(rl::simulate<AtomicRingBufferTest<10, 10, 5, 100>>(params));
    //TODO: Fix numItems so can handle mismatched producers and consumers
    //CHECK(rl::simulate<AtomicRingBufferTest<2, 1, 5, 10>>());
    //CHECK(rl::simulate<AtomicRingBufferTest<1, 2, 5, 10>>());
}

struct RJobTest : rl::test_suite<RJobTest, 3> {
    char jobmem[rjob::GetRequiredMemory()];
    rl::atomic<int> x;

    void before() {
        rjob::Initialize(jobmem);
        rjob::Startup(false);
        x($) = 0;
    }

    void thread(unsigned index) {
        rjob::JobDesc jobs[] = {rjob::JobDesc([](void*) {}, nullptr)};
        rjob::RunJobs(jobs, 1);
        x($)++;
    }

    void after() {
        Assert(x($) == 3, "Unexpected addition");
        rjob::Shutdown();
        rjob::Deinitialize();
    }
};

TEST_CASE("rjob relacy test") {
    CHECK(rl::simulate<RJobTest>());
}
