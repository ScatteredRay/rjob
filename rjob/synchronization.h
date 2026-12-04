#ifndef _RJOB_SYNCHRONIZATION_H_
#define _RJOB_SYNCHRONIZATION_H_

#include "rjob/platform.h"

namespace rjob {

    template <typename T, uint32 _maxItems>
    class AtomicRingBuffer {
    private:
        Platform::Atomic<uint64> getput;
    public:
        static constexpr uint32 maxItems = _maxItems;
        void Push(T& value) {
        }
        // Convert to Result<T>
        bool TryPop(T& dest) {
            return false;
        }

        bool IsEmpty() {
            return true;
        }
    };
}

#endif //_RJOB_SYNCHRONIZATION_H_