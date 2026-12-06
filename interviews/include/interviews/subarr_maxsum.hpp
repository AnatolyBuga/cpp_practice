#pragma once
#include <vector>

// Maximum sum contiguous subarray (Kadane's algorithm).
// Returns the subarray itself; empty when nums is empty.
std::vector<int> maxSubarr(const std::vector<int>& nums);

// Just the sum. Returns 0 for an empty input.
int max_subarray_sum(const std::vector<int>& nums);

void run_subarrmaxsum();
void subarr_maxsum_playground();
