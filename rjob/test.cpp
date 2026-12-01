#include "rjob/rjob.h"

#include <doctest.h>

TEST_CASE("rjob startup and shutdown") {
    char jobmem[rjob::GetRequiredMemory()];
    rjob::Initialize(jobmem);
    rjob::Startup(false);
    rjob::Shutdown();
    rjob::Deinitialize();
}
