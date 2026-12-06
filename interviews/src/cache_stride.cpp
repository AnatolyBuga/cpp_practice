#include "interviews/cache_stride.hpp"

#include <chrono>
#include <print>
#include <vector>

namespace {

volatile long sink = 0;   // stops the optimiser deleting the loops

// Times f, after one warm-up run so we measure caching, not page faults.
template <class F>
double ms(F f) {
    f();
    const auto t0 = std::chrono::steady_clock::now();
    f();
    const auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

}  // namespace

void cache_stride_playground() {
    constexpr std::size_t kN = 2'000'000;   // both loops touch exactly this many ints
    constexpr std::size_t kS = 16;          // 16 ints = 64 bytes = exactly one cache line

    std::vector<int> dense(kN, 1);          //   8 MB, and we read every int in it
    std::vector<int> spread(kN * kS, 1);    // 128 MB, and we read every 16th int

    // Same number of additions in both. The only difference is how many cache
    // lines get touched:  dense = kN/16 lines,  spread = kN lines. 16x more.
    const double read_dense = ms([&] {
        long s = 0;
        for (std::size_t i = 0; i < kN; ++i) s += dense[i];
        sink = s;
    });
    const double read_spread = ms([&] {
        long s = 0;
        for (std::size_t i = 0; i < kN * kS; i += kS) s += spread[i];
        sink = s;
    });

    // Same comparison, but writing. Writing is worse: to store into a line the
    // CPU must own the whole line, so a store to an uncached line LOADS it
    // first. A wasteful write pattern pays a miss just like a read does.
    const double write_dense = ms([&] {
        for (std::size_t i = 0; i < kN; ++i) dense[i] = 2;
        sink = dense[0];
    });
    const double write_spread = ms([&] {
        for (std::size_t i = 0; i < kN * kS; i += kS) spread[i] = 2;
        sink = spread[0];
    });

    std::println("Stride: {} additions either way, 16x more cache lines on the right", kN);
    std::println("  read    every int {:6.1f} ms   every 16th {:6.1f} ms   -> {:.1f}x",
                 read_dense, read_spread, read_spread / read_dense);
    std::println("  write   every int {:6.1f} ms   every 16th {:6.1f} ms   -> {:.1f}x",
                 write_dense, write_spread, write_spread / write_dense);
}
