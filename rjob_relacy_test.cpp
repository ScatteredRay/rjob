#include <doctest.h>
#include <relacy/relacy.hpp>

struct rjob_test : rl::test_suite<rjob_test, 2> {
    rl::atomic<int> x;

    void before() {
        x($) = 0;
    }

    void thread(unsigned index) {
        x($) = x($) + 1;
    }

    void after() {
        RL_ASSERT(x($) == 2);
    }
};

TEST_CASE("rjob relacy test") {
    rl::simulate<rjob_test>();
}
