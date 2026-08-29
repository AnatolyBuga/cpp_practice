#include <unordered_map>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <cassert>
#include <utility>  // For std::move


// leetcode 403
// If the frog's last jump was k units, its next jump must be either k - 1, k, or k + 1 units.
// stones is stone's positions
bool can_jump_to_last(std::vector<int>&& stones) {
    int n = stones.size();
    // possible jumps from water
    std::unordered_map<int, std::unordered_set<int>> jumps; // jumps from stone

    // First pre-populate the map
    for(int i=0;i<n;i++){
        jumps[stones[i]] = {};
    }
    jumps.insert({0, {1, }});

    // jumps.insert({1, {1, 2}});

    // Now jump
    for(int s=0; s<n; s++){
        // jumps[stones[i]] = {};
        auto current_stone = stones[s]; // eg 0, 1, 3, 6

        for(auto jump: jumps[current_stone]){
            int stone_plus_jump = current_stone + jump;

            // finished
            if ( stone_plus_jump==stones[n-1] ) {
                return true;
            }

            // Check if frog jumped to a stone or water
            if ( jumps.find(stone_plus_jump) != jumps.end() ) {

                if(jump-1>0){ // 0 or negative jump makes no sense 
                    jumps[stone_plus_jump].insert(jump-1);
                }
                jumps[stone_plus_jump].insert(jump);
                jumps[stone_plus_jump].insert(jump+1);
            }
        }
    };

    return false;
};

void frogjump_playground(){
      std::cout << "Frog Jump Playground" << std::endl;

      std::vector<int> s1{0, 1, 3, 5, 6, 8, 12, 17};
      std::vector<int> s2{0, 1, 2, 3, 4, 8, 9 , 11};

      assert(can_jump_to_last(std::move(s1)));
      assert(!can_jump_to_last(std::move(s2)));

};
