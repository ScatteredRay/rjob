#ifndef _RJOB_SYNCHRONIZATION_H_
#define _RJOB_SYNCHRONIZATION_H_

#include "rjob/platform.h"

namespace rjob {

    inline uint32 High32(uint64 value) {
        return value >> 32;
    }

    inline uint32 Low32(uint64 value) {
        return value & 0xFFFFFFFFULL;
    }

    inline uint32 HighLow64(uint32 high32, uint32 low32) {
        return ((uint64)high32 << 32ULL) | low32;
    }

    template <typename T, uint32 _maxItems>
    class AtomicRingBuffer {
    public:
        static constexpr uint32 maxItems = _maxItems;
    private:
        Platform::Atomic<uint64> getput = {0};
        T data[maxItems] = {0};
    public:
        void Push(T& value) {
            uint64 gp = getput($).load(rl::memory_order_relaxed);
            uint32 np;

            while (true) {
                uint32 g = High32(gp);
                uint32 p = Low32(gp);

                np = (p + 1) % maxItems;

                if(np == g) {
                    // queue full, we should probabally raise this somehow so we know that the buffer is too small.
                    rjob::Platform::Yield();
                    continue;
                }

                uint64 ngp = HighLow64(g, np);

                if(getput($).compare_exchange_weak(gp, ngp, rl::memory_order_acquire, rl::memory_order_relaxed)) {
                    break;
                }
            }
            //TODO: we need to prevent pops untill after we do this copy.
            data[np]($) = value($);
        }
        // Convert to Result<T>
        bool TryPop(T& dest) {
            uint64 gp = getput($).load(rl::memory_order_relaxed);

            uint32 g = High32(gp);
            uint32 p = Low32(gp);

            if(g == p) {
                // Empty queue.
                return false;
            }

            uint32 ng = (g + 1) % maxItems;

            //TODO: Valid item?
            T item = data[ng];

            uint64 ngp = HighLow64(ng, p);

            if(getput($).compare_exchange_weak(gp, ngp, rl::memory_order_release)) {
                dest($) = item($);
                return true;
            }
            return false;
        }

        bool IsEmpty() {
            return true;
        }
    };
}

#endif //_RJOB_SYNCHRONIZATION_H_