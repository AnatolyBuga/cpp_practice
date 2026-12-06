// ---------------------------------------------------------------------------
// Minimal acquire/release demo: handing data from one thread to another.
//
// STANDALONE - has its own main(), so NOT listed in interviews/CMakeLists.txt:
//
//     g++ -std=c++23 -O2 -pthread interviews/src/mem_ordering.cpp -o /tmp/mo && /tmp/mo
//
// THE PROBLEM IN PLAIN ENGLISH
// Your source code says "write the data, then set the flag". But nobody
// promises the rest of the world sees it in that order. The compiler may
// reorder the two stores, and the CPU may make them visible to other cores out
// of order. On x86 you would rarely notice. On ARM, which reorders much more
// freely, you would.
//
// So the consumer can see ready == true while data is still the OLD value. It
// read the flag that said "the parcel has arrived" and found an empty box.
//
// THE FIX IN PLAIN ENGLISH
//   RELEASE on a store = "publish". Everything I wrote BEFORE this store is
//                        finished and visible to anyone who sees this store.
//                        Think of it as sealing a parcel: nothing already
//                        inside can leak out past the seal.
//
//   ACQUIRE on a load  = "subscribe". Once I see this value, I also see
//                        everything the publisher wrote before releasing it.
//                        Nothing I read AFTER this can be hoisted above it.
//
// They only work as a PAIR, on the SAME variable. Release alone publishes to
// nobody; acquire alone subscribes to nothing.
// ---------------------------------------------------------------------------
#include <atomic>
#include <print>
#include <thread>

std::atomic<int>  data{0};        // the payload
std::atomic<bool> ready{false};   // the "payload is ready" flag

int main() {
    int wrong = 0;
    const int trials = 100000;

    for (int t = 0; t < trials; ++t) {
        data.store(0, std::memory_order_relaxed);
        ready.store(false, std::memory_order_relaxed);

        std::thread producer([]{
            // Write the payload first. Plain relaxed store: on its own it
            // carries no ordering promise at all.
            data.store(42, std::memory_order_relaxed);

            // Then PUBLISH. This release store is the seal: any thread that
            // sees ready == true is guaranteed to also see data == 42.
            ready.store(true, std::memory_order_release);
        });

        std::thread consumer([&]{
            // Spin until we see the flag. The acquire load is the subscription:
            // the moment it returns true, the producer's earlier writes are
            // visible to us.
            while (!ready.load(std::memory_order_acquire)) { }

            // Guaranteed 42. Without the release/acquire pair above, this read
            // could legally return 0 - we would have been told the parcel
            // arrived and found it empty.
            if (data.load(std::memory_order_relaxed) != 42) ++wrong;
        });

        producer.join();
        consumer.join();
    }

    std::println("acquire/release: {} wrong out of {} handovers", wrong, trials);
    std::println("");
    std::println("What the orderings cost on this aarch64 machine:");
    std::println("  relaxed store   ->  strb    (plain store, no ordering)");
    std::println("  release store   ->  stlrb   (store-release, one instruction)");
    std::println("  relaxed load    ->  ldrb    (plain load, no ordering)");
    std::println("  acquire load    ->  ldarb   (load-acquire, one instruction)");
    std::println("");
    std::println("See for yourself:");
    std::println("  g++ -O2 -S -o - interviews/src/mem_ordering.cpp | grep -E 'stlr|ldar'");
    std::println("");
    std::println("NOTE: swapping release/acquire for relaxed will probably STILL");
    std::println("print 0 wrong. Races are not reliably reproducible - that is");
    std::println("exactly why they are dangerous. The guarantee is what matters,");
    std::println("not whether today's run happened to get away with it.");
}
