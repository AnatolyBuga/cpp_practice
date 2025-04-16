#include <unordered_map>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <cassert>
#include <utility>  // For std::move



bool can_jump_to_last(std::vector<int>&& stones) {
    int n = stones.size();
    std::unordered_map<int, std::unordered_set<int>> jumps; // jumps from stone

    // First populate the map
    for(int i=0;i<n;i++){
        jumps[stones[i]] = {};
    }
    jumps.insert({0, {1, }});

    // jumps.insert({1, {1, 2}});

    // Now jump
    for(int i=0; i<n; i++){
        // jumps[stones[i]] = {};
        auto current_stone = stones[i];

        for(auto jump: jumps[current_stone]){
            int jump_from_stone = current_stone + jump;

            if ( jump_from_stone==stones[n-1] ) {
                return true;
            }

            // Check if frog jumped to a stone or water
            if ( jumps.find(jump_from_stone) != jumps.end() ) {

                if(jump-1>0){
                    jumps[jump_from_stone].insert(jump-1);
                }
                jumps[jump_from_stone].insert(jump);
                jumps[jump_from_stone].insert(jump+1);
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
