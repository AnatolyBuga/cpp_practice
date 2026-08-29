#pragma once
#include <string>

// Longest common SUBSTRING (contiguous), via dynamic programming.
// Not to be confused with longest common SUBSEQUENCE, which allows gaps.
std::string longest_common_substring(const std::string& s, const std::string& k);

// Same result, two rows of scratch space instead of the full table.
std::string longest_common_substring_better(const std::string& s, const std::string& k);

void longest_common_substr_playground();
