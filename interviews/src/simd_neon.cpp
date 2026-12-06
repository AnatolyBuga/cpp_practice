// ---------------------------------------------------------------------------
// Minimal SIMD example: A[i] += B, scalar vs ARM NEON.
// Adapted from https://vectrx.substack.com/p/simd-a-practical-guide (x86/SSE).
//
// STANDALONE - has its own main(), so it is deliberately NOT listed in
// interviews/CMakeLists.txt. Compile and run it directly:
//
//     g++ -std=c++23 -O2 interviews/src/simd_neon.cpp -o /tmp/simd && /tmp/simd
//
// -O2 MATTERS. Lower and the scalar loop is needlessly slow; at -O3 GCC
// auto-vectorises the scalar loop too and both versions become identical.
// At -O2 GCC's "very-cheap" cost model leaves the plain loop scalar, which is
// what makes the comparison meaningful. Check it yourself with:
//
//     g++ -std=c++23 -O2 -S -o - interviews/src/simd_neon.cpp | grep fadd
//     // fadd s..     = scalar, 1 float
//     // fadd v..4s   = vector, 4 floats at once
// ---------------------------------------------------------------------------
#include <arm_neon.h>
#include <chrono>
#include <print>
#include <vector>

using f32 = float;

// 4096 floats = 16 KB, fits in L1 so we measure arithmetic, not memory.
constexpr std::size_t kN     = 4096;
constexpr int         kIters = 20000;

__attribute__((noinline))
void add_scalar(f32* A, f32 B, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) A[i] += B;     // one add per iteration
}

__attribute__((noinline))
void add_neon(f32* A, f32 B, std::size_t n) {
    const float32x4_t vb = vdupq_n_f32(B);             // B in all 4 lanes
    std::size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        float32x4_t va = vld1q_f32(A + i);             // load 4 floats
        va = vaddq_f32(va, vb);                        // FOUR adds, ONE instruction
        vst1q_f32(A + i, va);                          // store 4 floats
    }
    for (; i < n; ++i) A[i] += B;                      // tail, if n % 4 != 0
}

template <class F>
double best_ms(F&& f) {
    double best = 1e30;
    for (int r = 0; r < 5; ++r) {                      // best of 5, ignore noise
        const auto t0 = std::chrono::steady_clock::now();
        f();
        const auto t1 = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (ms < best) best = ms;
    }
    return best;
}

int main() {
    std::vector<f32> a(kN, 1.0f);

    const double scalar = best_ms([&]{ for (int k=0;k<kIters;++k) add_scalar(a.data(), 1.0f, kN); });
    const double neon   = best_ms([&]{ for (int k=0;k<kIters;++k) add_neon  (a.data(), 1.0f, kN); });

    std::println("A[i] += B   on {} floats, {} iterations", kN, kIters);
    std::println("  scalar  {:>8.2f} ms   1.00x", scalar);
    std::println("  NEON    {:>8.2f} ms   {:.2f}x", neon, scalar / neon);
    std::println("");
    std::println("4 floats per instruction, so ~4x is the ceiling.");
    std::println("(a[0] = {} - printed so the loops cannot be optimised away)", a[0]);
}
