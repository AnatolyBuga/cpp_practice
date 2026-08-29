#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <new>
#include <thread>
#include <vector>
#include "interviews/cache_alignment.hpp"

namespace {   // internal linkage: these names stay private to this file

// ---------------------------------------------------------------------------
// THE ONE FACT EVERYTHING BELOW FOLLOWS FROM
// ---------------------------------------------------------------------------
// The CPU never reads one byte from RAM. It reads a whole CACHE LINE - 64 bytes
// on every x86-64 and aarch64 and on Apple silicon it is 128. Touch one byte, you paid for
// all 64. Two variables in the same line are, as far as the hardware is
// concerned, ONE object.
//
// The standard exposes this as std::hardware_destructive_interference_size
// (keep apart -> avoid false sharing) and ..._constructive_... (keep together
// -> share a line on purpose). libstdc++ warns about ABI stability when you use
// them across a library boundary, so a plain constant is fine here.
constexpr std::size_t kCacheLine = 64;

template <class F>
double time_ms(F&& f) {
    const auto t0 = std::chrono::steady_clock::now();
    f();
    const auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

// Somewhere for benchmark results to go so the optimiser cannot delete the loop.
// volatile tells the compiler:  don't optimise away reads or writes to it
volatile double sink = 0.0;

void row(const char* label, double ms, double baseline = 0.0) {
    std::cout << "    " << std::left << std::setw(34) << label
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(8) << ms << " ms";
    if (baseline > 0.0)
        std::cout << "   (" << std::setprecision(1) << baseline / ms << "x)";
    std::cout << "\n";
}

// ---------------------------------------------------------------------------
// 1. NATURAL ALIGNMENT AND PADDING
// ---------------------------------------------------------------------------
// Every type has an alignment: an int (4 bytes) must sit at an address that is
// a multiple of 4, a double at a multiple of 8. The compiler inserts PADDING
// between members to keep that promise. Member order is therefore member cost.
//
// It also pads the END of the struct, for a separate reason: ARRAYS ARE
// CONTIGUOUS. There is no gap between elements, so element[i] is always at
// base + i * sizeof(T) - sizeof is the compiler's only lever on where element 1
// begins. Interior padding is worked out once, for an object starting at offset
// 0, so it can only fix members RELATIVE to the struct start; it says nothing
// about where the struct itself lands. If Good below were 14 bytes, element[1]
// would start 14 bytes in and its double would sit at offset 14 - misaligned.
// Rounding up to 16 puts every element, and therefore every member of every
// element, back on a legal boundary. Hence for every type in C++:
//     sizeof(T) % alignof(T) == 0

// Members are laid out in DECLARATION ORDER, at increasing offsets. Before
// placing each one the compiler rounds the current offset UP to a multiple of
// that member's alignment; the skipped bytes are padding.
struct Bad {
    char   a;        // alignof 1 -> offset  0. Next free byte is 1.
                     //   pad[7]: b needs offset % 8 == 0, and 1 is not.
                     //   Round 1 up to 8 -> 7 wasted bytes.
    double b;        // alignof 8 -> offset  8, occupies 8..15
    char   c;        // alignof 1 -> offset 16, next free byte is 17
                     //   pad[3]: d needs offset % 4 == 0, and 17 is not.
                     //   Round 17 up to 20 -> 3 wasted bytes.
    std::int32_t d;  // alignof 4 -> offset 20, occupies 20..23
};                   // -> 24 bytes, 10 of them padding

// Same four members, widest first. Each offset already lands on a legal
// boundary, so nothing is skipped in the middle.
struct Good {
    double b;        // offset  0, occupies 0..7
    std::int32_t d;  // offset  8  (8 % 4 == 0, no rounding needed)
    char   a;        // offset 12
    char   c;        // offset 13, next free byte is 14
};                   // -> 16 bytes. The 2 TAIL bytes are padding too: sizeof
                     //    must be a multiple of alignof (8), where 8 is
                     // the largest alignment among members.
                     // so that in an
                     //    array, element[1] also starts 8-byte aligned.

// alignas over-aligns a type. Now one object owns a whole line: nothing else
// can share it, which is what you want for a hot mutable counter.
struct alignas(kCacheLine) LinePinned {
    std::int64_t value;
};

void alignment_basics() {
    std::cout << "  1. sizeof / alignof - padding is decided by member order\n";
    std::cout << "    Bad  {char,double,char,int} sizeof=" << sizeof(Bad)
              << " alignof=" << alignof(Bad) << "\n";
    std::cout << "    Good {double,int,char,char} sizeof=" << sizeof(Good)
              << " alignof=" << alignof(Good) << "\n";
    std::cout << "    LinePinned (alignas 64)      sizeof=" << sizeof(LinePinned)
              << " alignof=" << alignof(LinePinned) << "\n";

    // 8 bytes saved per element is 8 MB saved per million elements, and it is
    // 8 MB the cache does not have to hold. Same data, fewer lines touched.
    std::cout << "    1M elements: Bad " << sizeof(Bad) << " MB vs Good "
              << sizeof(Good) << " MB\n";

    // An over-aligned type gets an over-aligned operator new automatically
    // (C++17). Before that you needed posix_memalign / _aligned_malloc.
    auto p = std::make_unique<LinePinned>();
    std::cout << "    new LinePinned -> address % 64 = "
              << (reinterpret_cast<std::uintptr_t>(p.get()) % kCacheLine)
              << "  (0 = starts on a line boundary)\n";
}

// ---------------------------------------------------------------------------
// 2. LINE STRADDLING
// ---------------------------------------------------------------------------
// Correct alignment is not the same as fitting in one line. A 16-byte object
// aligned to 8 can start at offset 56 and spill into the next line: one load
// becomes two, and an atomic on it may lose its lock-free single-line guarantee.

struct Sixteen { std::int64_t a, b; };

void straddling() {
    std::cout << "  2. straddling - correctly aligned can still span 2 lines\n";
    alignas(kCacheLine) unsigned char buffer[128]{};

    for (std::size_t offset : {0u, 56u, 64u}) {
        auto* s = new (buffer + offset) Sixteen{};   // placement new
        const auto addr  = reinterpret_cast<std::uintptr_t>(s);
        const auto start = addr % kCacheLine;
        const bool split = start + sizeof(Sixteen) > kCacheLine;
        std::cout << "    offset " << std::setw(2) << offset
                  << ": starts at byte " << std::setw(2) << start
                  << " of its line -> " << (split ? "SPLIT across 2 lines"
                                                  : "fits in 1 line") << "\n";
    }
}

// ---------------------------------------------------------------------------
// 3. FALSE SHARING  - the expensive one
// ---------------------------------------------------------------------------
// Two threads, two DIFFERENT variables, no data race, no shared state in the
// source. But if the two variables live in the same cache line, the coherence
// protocol (MESI) can only give the line to one core at a time in Modified
// state. Every write on core A invalidates core B's copy and vice versa: the
// line ping-pongs over the interconnect. The fix is padding, not locking.

struct Together {                     // both counters in one line
    std::atomic<std::int64_t> a{0};
    std::atomic<std::int64_t> b{0};
};

struct Apart {                        // one line each
    alignas(kCacheLine) std::atomic<std::int64_t> a{0};
    alignas(kCacheLine) std::atomic<std::int64_t> b{0};
};

template <class Pair>
double hammer(Pair& p, std::int64_t iters) {
    return time_ms([&] {
        // relaxed: we want the memory traffic, not any ordering
        std::thread t1([&] { for (std::int64_t i = 0; i < iters; ++i)
                                 p.a.fetch_add(1, std::memory_order_relaxed); });
        std::thread t2([&] { for (std::int64_t i = 0; i < iters; ++i)
                                 p.b.fetch_add(1, std::memory_order_relaxed); });
        t1.join();
        t2.join();
    });
}

void false_sharing() {
    constexpr std::int64_t kIters = 8'000'000;
    std::cout << "  3. false sharing - 2 threads, 2 independent counters\n";

    Together together;
    Apart    apart;
    const double slow = hammer(together, kIters);
    const double fast = hammer(apart,    kIters);

    std::cout << "    &a % 64 = " << (reinterpret_cast<std::uintptr_t>(&together.a) % kCacheLine)
              << ", &b % 64 = " << (reinterpret_cast<std::uintptr_t>(&together.b) % kCacheLine)
              << "  -> same line\n";
    row("same line (false sharing)", slow);
    row("alignas(64) apart", fast, slow);
}

// ---------------------------------------------------------------------------
// 4. SPATIAL LOCALITY - stride
// ---------------------------------------------------------------------------
// Identical work, identical instruction count. The only difference is how many
// distinct cache lines the loop touches. That is the whole benchmark.

void stride() {
    constexpr std::size_t kTouched = 4'000'000;
    constexpr std::size_t kStride  = kCacheLine / sizeof(std::int32_t);  // 16
    std::vector<std::int32_t> v(kTouched * kStride, 1);

    std::cout << "  4. stride - same number of additions, different lines\n";

    const double dense = time_ms([&] {
        std::int64_t s = 0;
        for (std::size_t i = 0; i < kTouched; ++i) s += v[i];  // 16 ints per line
        sink = static_cast<double>(s);
    });

    const double sparse = time_ms([&] {
        std::int64_t s = 0;
        for (std::size_t i = 0; i < kTouched * kStride; i += kStride)
            s += v[i];                                          // 1 int per line
        sink = static_cast<double>(s);
    });

    row("stride 1  (16 ints per line)", dense, sparse);
    row("stride 16 (1 int per line)",   sparse);
}

// ---------------------------------------------------------------------------
// 5. AoS vs SoA
// ---------------------------------------------------------------------------
// Array of Structs: one particle is contiguous, so a loop that reads only .x
// drags y,z and the payload through the cache with it. Struct of Arrays: the
// x's are contiguous, so every byte the CPU fetched is a byte you asked for.

struct Particle {                 // 64 bytes = exactly one line
    float x, y, z;
    float payload[13];
};

struct ParticlesSoA {
    std::vector<float> x, y, z;
    explicit ParticlesSoA(std::size_t n) : x(n, 1.0f), y(n, 1.0f), z(n, 1.0f) {}
};

void aos_vs_soa() {
    constexpr std::size_t kN = 2'000'000;      // 128 MB as AoS, 8 MB of x
    std::cout << "  5. AoS vs SoA - summing one field of " << kN << " objects\n";

    std::vector<Particle> aos(kN, Particle{1.0f, 1.0f, 1.0f, {}});
    ParticlesSoA          soa(kN);

    const double aos_ms = time_ms([&] {
        double s = 0;
        for (const auto& p : aos) s += p.x;    // 4 useful bytes per 64 fetched
        sink = s;
    });

    const double soa_ms = time_ms([&] {
        double s = 0;
        for (float f : soa.x) s += f;          // 64 useful bytes per 64 fetched
        sink = s;
    });

    row("AoS  (sizeof(Particle)=64)", aos_ms);
    row("SoA  (x packed together)",   soa_ms, aos_ms);
}

} // anonymous namespace

// ---------------------------------------------------------------------------

void cache_alignment_playground() {
    std::cout << "Cache alignment (line = " << kCacheLine << " bytes, "
              << std::thread::hardware_concurrency() << " hw threads)\n";

    alignment_basics();
    // straddling();
    // false_sharing();
    // stride();
    // aos_vs_soa();

    // Rules of thumb:
    //   - order members widest-first to kill padding
    //   - alignas(64) anything two threads write to independently
    //   - iterate in the order memory is laid out; stride 1 or nothing
    //   - split hot fields from cold payload (AoS -> SoA) when you scan one field
    //   - measure: `perf stat -e cache-misses,LLC-load-misses ./bin/FIRST`
}
