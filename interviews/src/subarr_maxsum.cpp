#include <iostream>
#include <vector>
#include "interviews/subarr_maxsum.hpp"

// ---------------------------------------------------------------------------
// Kadane's algorithm. One pass, O(n) time, O(1) extra memory.
//
// Walking left to right, at each element there are only two options:
//   - start a NEW subarray here            -> current_sum = nums[i]
//   - EXTEND the one we are already in     -> current_sum += nums[i]
// Take whichever is bigger. Starting fresh wins exactly when the running sum
// has gone negative, because a negative prefix can only drag us down.
//
//   nums          -2   1  -3   4  -1   2   1  -5   4
//   current_sum   -2   1  -2   4   3   5   6   1   5
//   max_sum       -2   1   1   4   4   5   6   6   6   <- best is 6
//                                      ^^^^^^^ = [4,-1,2,1]
// ---------------------------------------------------------------------------
std::vector<int> maxSubarr(const std::vector<int>& nums) {

    // Guard: the algorithm seeds itself from nums[0].
    if (nums.empty()) return {};

    int max_sum = nums[0];
    int current_sum = nums[0]; // either prev element or sum of last X elems(as long as current sum is > 0)
    std::size_t start_index = 0, end_index = 0, temp_start_index = 0;

    for (std::size_t i = 1; i < nums.size(); ++i) {
        // This case only kicks in when CURR_SUM IS NEGATIVE
        // BECAUSE if the negative curr_sum is < max_sum then we  return curr_sum
        // eg 100 < 99 + 100
        if (nums[i] > current_sum + nums[i]) {
            current_sum = nums[i];
            // remember where this fresh subarray began; it only becomes the
            // real answer if it later beats max_sum
            temp_start_index = i;
        } else { // add to current_sum even if negative, 
            //we check if that is global max next
            current_sum += nums[i];
        }

        // check if global max
        if (current_sum > max_sum) {
            max_sum = current_sum;
            start_index = temp_start_index;
            end_index = i;
        }
    }

    return std::vector<int>(nums.begin() + static_cast<std::ptrdiff_t>(start_index),
                            nums.begin() + static_cast<std::ptrdiff_t>(end_index) + 1);
}

int max_subarray_sum(const std::vector<int>& nums) {
    if (nums.empty()) return 0;

    int max_sum     = nums[0];
    int current_sum = nums[0];

    for (std::size_t i = 1; i < nums.size(); ++i) {
        // start fresh, or extend -- whichever is larger
        current_sum = (nums[i] > current_sum + nums[i]) ? nums[i]
                                                        : current_sum + nums[i];
        if (current_sum > max_sum) max_sum = current_sum;
    }
    return max_sum;
}

// ---------------------------------------------------------------------------

void run_subarrmaxsum() {
    std::vector<int> nums = {-1, -100, -103};
    std::vector<int> res = maxSubarr(nums);
    for (const int i : res) std::cout << i << " ";
}

void subarr_maxsum_playground() {
    std::cout << "Max sum subarray (Kadane)\n";

    const std::vector<std::vector<int>> cases = {
        {-2, 1, -3, 4, -1, 2, 1, -5, 4},  // -> [4 -1 2 1] sum 6
        {1, 2, 3, 4},                     // all positive -> whole array
        {-1, -100, -103},                 // all negative -> least bad single
        {5},                              // single element
        {},                               // empty
        {0, 0, 0},                        // all zero
        {-2, -1, 5, -1, 5, -50},          // -> [5 -1 5] sum 9
    };

    for (const auto& nums : cases) {
        std::cout << "  [";
        for (std::size_t i = 0; i < nums.size(); ++i) std::cout << (i ? " " : "") << nums[i];
        std::cout << "] -> ";

        const std::vector<int> best = maxSubarr(nums);
        if (best.empty()) {
            std::cout << "(empty input)\n";
        } else {
            std::cout << "[";
            for (std::size_t i = 0; i < best.size(); ++i) std::cout << (i ? " " : "") << best[i];
            std::cout << "]  sum " << max_subarray_sum(nums) << "\n";
        }
    }
}
