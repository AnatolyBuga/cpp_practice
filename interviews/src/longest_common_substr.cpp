#include <iostream>
#include <string>
#include <vector>
#include "interviews/longest_common_substr.hpp"

// ---------------------------------------------------------------------------
// dp[i][j] = length of the common substring that ENDS exactly at s[i] and k[j].
//            0 if s[i] != k[j], because a substring must be contiguous: the
//            moment the characters differ the run is broken.
//
// If the characters match, the run is whatever ran up to the previous pair,
// plus one:   dp[i][j] = dp[i-1][j-1] + 1
//
//        g  j  k  4  3  6  7  d  e  f  x
//     a  0  0  0  0  0  0  0  0  0  0  0
//     b  0  0  0  0  0  0  0  0  0  0  0
//     c  0  0  0  0  0  0  0  0  0  0  0
//     d  0  0  0  0  0  0  0  1  0  0  0
//     e  0  0  0  0  0  0  0  0  2  0  0     <- diagonal run building up
//     f  0  0  0  0  0  0  0  0  0  3  0
//     x  0  0  0  0  0  0  0  0  0  0  4     <- best_len = 4 ends here
//
// The run always grows along a DIAGONAL, which is why the recurrence looks
// back at [i-1][j-1] and nowhere else.
//
// Note: this uses O(len(s) * len(k)) memory. Only the previous ROW is ever
// read, so it can be reduced to two rows if the strings get large.
// ---------------------------------------------------------------------------
std::string longest_common_substring(const std::string& s, const std::string& k) {

    // dp is s.size() rows by k.size() columns, all zero.
    // Same as python: dp = [[0] * len(k) for _ in range(len(s))]
    std::vector<std::vector<std::size_t>> dp(s.size(),
                                             std::vector<std::size_t>(k.size(), 0));

    std::size_t best_len   = 0;   // longest run seen so far
    std::size_t best_end_s = 0;   // index in s of that run's LAST character

    for (std::size_t _s = 0; _s < s.size(); ++_s) {
        for (std::size_t _k = 0; _k < k.size(); ++_k) {

            // IF WE MATCH
            if (s[_s] == k[_k]) {

                // On the top row or left column there is no [i-1][j-1] to read,
                // so the run can only be 1 so far.
                if (_s == 0 || _k == 0) {
                    dp[_s][_k] = 1; // _s _k is a match 
                } else {
                    dp[_s][_k] = dp[_s-1][_k-1] + 1;
                }

                if (dp[_s][_k] > best_len) {
                    best_len = dp[_s][_k];
                    // Why i? Because dp[i][j] counts a run ENDING at s[i].
                    // So i is the index of its last character, and the run
                    // occupies s[i - best_len + 1 .. i] inclusive.
                    best_end_s = _s;
                }
            }

            // else: leave dp[i][j] at 0, the run is broken
        }
    }

    // Python's s[a:b] silently clamps out-of-range indices; C++ substr THROWS
    // std::out_of_range. With no match at all we would ask for substr(1, 0) on
    // a possibly empty string, so guard it explicitly.
    if (best_len == 0) return {};

    // python: s[best_end_s + 1 - best_len : best_end_s + 1]
    // C++ substr takes (start, LENGTH) rather than (start, end).
    return s.substr(best_end_s + 1 - best_len, best_len);
}

// ---------------------------------------------------------------------------
// SAME algorithm, O(k.size()) memory instead of O(s.size() * k.size()).
//
// dp[i][j] only ever reads dp[i-1][j-1], so rows older than the previous one
// are dead weight. Keep just two: the previous row and the one being filled.
// ---------------------------------------------------------------------------
std::string longest_common_substring_better(const std::string& s, const std::string& k) {

    if (s.empty() || k.empty()) return {};

    std::vector<std::vector<std::size_t>> dp(2, // current and previous
                                             std::vector<std::size_t>(k.size(), 0));
    constexpr std::size_t PREV = 0;
    constexpr std::size_t CUR  = 1;

    std::size_t best_len   = 0;   // longest run seen so far
    std::size_t best_end_s = 0;   // index in s of that run's LAST character

    for (std::size_t _s = 0; _s < s.size(); ++_s) {
        for (std::size_t _k = 0; _k < k.size(); ++_k) {

            if (s[_s] == k[_k]) {
                // No [_s-1][_k-1] exists on the first row or first column,
                // so the run can only be 1 so far.
                dp[CUR][_k] = (_s == 0 || _k == 0) ? 1 : dp[PREV][_k-1] + 1;
            } else {
                // MUST clear it. In the full table this cell was still 0 from
                // construction, but here the row is REUSED, so a stale value
                // from two rows ago would be read as a live run. This single
                // line is the whole difference between working and subtly wrong.
                dp[CUR][_k] = 0;
            }

            if (dp[CUR][_k] > best_len) {
                best_len = dp[CUR][_k];
                // i is the index of the run's last character, so the run
                // occupies s[i - best_len + 1 .. i] inclusive.
                best_end_s = _s;
            }
        }

        // Finished this row: it becomes the previous one. Swapping two vectors
        // is O(1) -- it exchanges their internal buffer pointers, it does not
        // copy any elements.
        // Now CUR is no longer CUR
        std::swap(dp[PREV], dp[CUR]);
    }

    if (best_len == 0) return {};

    return s.substr(best_end_s + 1 - best_len, best_len);
}

// ---------------------------------------------------------------------------

void longest_common_substr_playground() {
    std::cout << "Longest common substring\n";

    const std::vector<std::pair<std::string, std::string>> cases = {
        {"abcdefxyz", "gjk4367defx"},   // -> defx
        {"ab",        "cbz"},           // -> b
        {"abc",       "xyz"},           // -> (none)
        {"",          "abc"},           // -> (none), empty input
        {"aaa",       "aa"},            // -> aa,  repeated characters
        {"abcdef",    "abcdef"},        // -> abcdef, identical
    };

    for (const auto& [a, b] : cases) {
        const std::string result = longest_common_substring(a, b);
        const std::string better = longest_common_substring_better(a, b);
        std::cout << "  " << a << "  vs  " << b << "  ->  "
                  << (result.empty() ? "(none)" : result)
                  << "  (len " << result.size() << ")"
                  << (result == better ? "  [both agree]" : "  [MISMATCH]")
                  << "\n";
    }

    
}
