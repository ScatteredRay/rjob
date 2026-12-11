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

    inline uint64 HighLow64(uint32 high32, uint32 low32) {
        return ((uint64)high32 << 32ULL) | low32;
    }


    // Simple Ring Buffer implementation, type T initialization isn't super C++ clean, best for POD data.
    template <typename T, uint32 _maxItems>
    class AtomicRingBuffer {
        struct BufferItem {
            // Make atomic enum, 0: uninitialized, 1: ready
            Platform::Atomic<uint32> status = {0};
            T item;
        };
    public:
        static constexpr uint32 maxItems = _maxItems;
    private:
        Platform::Atomic<uint64> getput = {0};
        BufferItem data[maxItems] = {0};
    public:
        bool TryPush(T& value) {
            uint64 gp = getput($).load(rl::memory_order_relaxed);
            uint32 np;

            while(true) {
                uint32 g = High32(gp);
                uint32 p = Low32(gp);

                np = (p + 1) % maxItems;

                if(np == g) {
                    // queue full, we should probabally raise this somehow so we know that the buffer is too small.
                    return false;
                }

                uint64 ngp = HighLow64(g, np);

                if(getput($).compare_exchange_weak(gp, ngp, rl::memory_order_relaxed)) {
                    break;
                }
            }
            while(data[np].status($).load(rl::memory_order_acquire) == 1) {
                //rjob::Platform::Pause();
            }
            data[np].item($) = value($);
            data[np].status($).store(1, rl::memory_order_release);
            return true;
        }
        void Push(T& value) {
            while(!TryPush(value)) {
                rjob::Platform::Yield();
            }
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

            if(data[ng].status($).load(rl::memory_order_acquire) == 0) {
                // Item not yet initialized
                return false;
            }
            //TODO: Valid item?
            T item = data[ng].item;

            uint64 ngp = HighLow64(ng, p);

            if(getput($).compare_exchange_weak(gp, ngp, rl::memory_order_relaxed)) {
                data[ng].status($).store(0, rl::memory_order_release);
                dest($) = item($);
                return true;
            }
            return false;
        }

        bool IsEmpty() {
            uint64 gp = getput($).load(rl::memory_order_relaxed);
            return High32(gp) == Low32(gp);
        }
    };
}

#endif //_RJOB_SYNCHRONIZATION_H_