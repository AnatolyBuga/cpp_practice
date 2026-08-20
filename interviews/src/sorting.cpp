#include <vector>
#include <iostream>
#include <print>

using VI = std::vector<int>;
void sort_inplace(VI& mut_v);   // <-- declaration, no body

// moves existing
// VI sort_move(VI&& v){
//     return v;
// }

// returns sorted copy
VI sorted_copy(const VI& v){

    // not ptr
    // if (v == nullptr){ return {}; };

    VI res = v; // copy
    
    sort_inplace(res);          // now the compiler knows this exists
    return res;

    return res;
}

//
void sort_inplace(VI& mut_v){
    
    // for (auto i:mut_v)

    // instead do index for loop
    // size_t is unsigned and .size() returns size_t, so when comparing i<mut_v.size() then no conversion needed
    // size_t is guaranteed to be big enough for any vector
    // write i+1<mut_v.size() in case size() is 0
    
    for (std::size_t i = 1; i<mut_v.size(); ++i){
        
        // i = 2
        auto a = mut_v[i]; // 1 @2

        size_t tmp_i = i;
        
        for (std::size_t j = i; j>0; --j){

            auto _j = j-1; // 1 ||| 0
            
            auto b = mut_v[_j]; // 3 @1 ||| 2@0
            
            if (b>a) { // swap and continue
                mut_v[_j] = a; // @1 = 1 |||  @0 = 1
                mut_v[tmp_i] = b; // @2 = 3 ||| @1 = 2
                tmp_i = _j; // now @1 ||| @0
            } else {break;}

            // now we need to continue 
        }
    }

}

void sorting_playground() {

    VI v1 = {3, 2, 1, 3, 1};
    VI v2 = sorted_copy(v1); // References are bound automatically at the call site so compiler knows v1 means &v1

    std::println("v2: {}", v2); 

    VI v4 = {3, 2, 1, 3, 1};
    sort_inplace(v4);

    std::println("v4: {}", v4); 

}