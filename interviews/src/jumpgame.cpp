#include <iostream>
#include <vector>
#include <cassert>
#include <utility>  // For std::move

// leet code 55


bool can_jump_to_last(std::vector<int>&& jumps) {
    int n = jumps.size();
    int maxreach = 0;

    if (n==1){
        return true;
    }

    for(int i=0; i<n-1 && i<=maxreach; i++){

        // new maxreach is current pos plus "maximum jump length at that position"
        maxreach = std::max(maxreach, i+jumps[i]);

        // we need to get to n-1
        if (maxreach >= n-1){
            return true;
        }

    }
    return false;
}


void jumpgame_playground(){
    std::cout << "JumpGam Playground" << std::endl;

    std::vector<int> s1{2,3,1,1,4};
    std::vector<int> s2{3,2,1,0,4};

    assert(can_jump_to_last(std::move(s1)));
    assert(!can_jump_to_last(std::move(s2)));

};
