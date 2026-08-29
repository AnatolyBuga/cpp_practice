#include <iostream>
#include <vector>
#include "interviews/max_profit.hpp"

// ---------------------------------------------------------------------------
// One pass, O(n) time, O(1) memory.
//
// To sell on day i for the most profit you want to have bought at the cheapest
// day before i. So sweep left to right carrying just two numbers: the cheapest
// price so far, and the best profit so far.
//
//   prices   7   1   5   3   6   4
//   min      7   1   1   1   1   1
//   profit   0   0   4   4   5   5
//
// min_so_far is always a day we have ALREADY passed, so buy-before-sell is
// guaranteed by construction and never needs checking.
// ---------------------------------------------------------------------------
float max_profit(const std::vector<float>& prices) {

    // Need two days: one to buy, a later one to sell.
    if (prices.size() < 2) return 0.0f;

    float min_so_far = prices[0];
    float profit     = 0.0f;

    for (std::size_t i = 1; i < prices.size(); ++i) {

        // Consider today as a SELL day first...
        if (prices[i] - min_so_far > profit) {
            profit = prices[i] - min_so_far;
        }

        // ...and only then as a future BUY day. The other order would let you
        // buy and sell on the same day.
        if (prices[i] < min_so_far) {
            min_so_far = prices[i];
        }
    }

    return profit;
}

// ---------------------------------------------------------------------------

void run_max_profit() {
    std::vector<float> nums = {-1, -2, 3, 1, 10};
    std::cout << max_profit(nums) << std::endl;
}

void max_profit_playground() {
    std::cout << "Max profit (one buy, one later sell)\n";

    const std::vector<std::vector<float>> cases = {
        {7, 1, 5, 3, 6, 4},      // -> 5
        {7, 6, 4, 3, 1},         // only falling -> 0
        {1, 2, 3, 4, 5},         // only rising  -> 4
        {-1, -2, 3, 1, 10},      // -> 12
        {5},                     // too short    -> 0
        {},                      // empty        -> 0
        {2, 2, 2},               // flat         -> 0
    };

    for (const auto& prices : cases) {
        std::cout << "  [";
        for (std::size_t i = 0; i < prices.size(); ++i) {
            std::cout << (i ? " " : "") << prices[i];
        }
        std::cout << "] -> " << max_profit(prices) << "\n";
    }
}
