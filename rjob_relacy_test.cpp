#include <doctest.h>
#include <relacy/relacy.hpp>

#include "rjob.h"

struct rjob_test : rl::test_suite<rjob_test, 3> {
    char jobmem[rjob::GetRequiredMemory()];
    rl::atomic<int> x;

    void before() {
        rjob::Initialize(jobmem);
        rjob::Startup(false);
        x($) = 0;
    }

    void thread(unsigned index) {
        rjob::JobDesc jobs[] = {
            rjob::JobDesc(
                [](void*) {
                }, nullptr)
        };
        rjob::RunJobs(jobs, 1);
    }

    void after() {
        RL_ASSERT(x($) == 2);
        rjob::Shutdown();
        rjob::Deinitialize();
    }
};

TEST_CASE("rjob relacy test") {
    rl::simulate<rjob_test>();
}
