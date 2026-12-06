#include "interviews/cache_layout.hpp"

#include <chrono>
#include <cstdint>
#include <list>
#include <print>
#include <vector>

namespace {

volatile long sink = 0;

template <class F>
double ms(F f) {
    f();
    const auto t0 = std::chrono::steady_clock::now();
    f();
    const auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

// A plausible record, sized to exactly one cache line.
struct Trade {
    std::int32_t symbol_id;   //  4 bytes - the only field the query below reads
    char         rest[60];    // 60 bytes - timestamp, price, venue, flags, ...
};
static_assert(sizeof(Trade) == 64);

}  // namespace

void cache_layout_playground() {
    constexpr std::size_t kN = 2'000'000;

    // --- 1. contiguous vs scattered ---------------------------------------
    std::vector<long> vec(kN, 1);   // one block: 8 longs arrive per miss
    std::list<long>   lst(kN, 1);   // kN separate allocations, joined by pointers

    const double t_vec = ms([&] { long s = 0; for (long x : vec) s += x; sink = s; });
    // A list also cannot be prefetched: the next address is unknown until the
    // current node has arrived, so you stall on every single element.
    const double t_lst = ms([&] { long s = 0; for (long x : lst) s += x; sink = s; });

    // --- 2. whole records vs the one field you need ------------------------
    std::vector<Trade>        recs(kN);   // 128 MB
    std::vector<std::int32_t> col(kN);    //   8 MB: that one field, on its own
    for (std::size_t i = 0; i < kN; ++i)
        col[i] = recs[i].symbol_id = static_cast<std::int32_t>(i % 500);

    // Reads 4 useful bytes out of every 64 fetched: 94% of the traffic wasted.
    const double t_recs = ms([&] {
        long n = 0; for (const auto& t : recs) n += (t.symbol_id == 42); sink = n; });
    // Same question, same answer, 16x less memory moved.
    const double t_col = ms([&] {
        long n = 0; for (std::int32_t s : col) n += (s == 42); sink = n; });

    std::println("Layout: same work, differently shaped data");
    std::println("  iterate 2M longs       vector {:6.1f} ms   list    {:6.1f} ms   -> {:.1f}x",
                 t_vec, t_lst, t_lst / t_vec);
    std::println("  count trades by symbol column {:6.1f} ms   records {:6.1f} ms   -> {:.1f}x",
                 t_col, t_recs, t_recs / t_col);
}
