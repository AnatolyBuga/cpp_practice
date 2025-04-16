#include <vector>
#include <iostream>

std::pair<float, float> balances(std::vector<float>&& transfers){
    // float bA = 0, bB = 0,
    // b is balance
    // mA is minimum A balance
    // mB is minimum B Balance expressed as a positive number
    float mA = 0, mB = 0, b=0;

    for (float t: transfers) {
        // bA -= t, bB += t;
        b -= t;

        if (b < 0) { // A is Negative
            mA = std::min(mA, b);
        } else { // B is Negative
            mB = std::max(mB, b);
        }

        
        // mA = std::min(mA, bA);
        // mB = std::min(mB, bB);
    }

    // double initialA = (mA < 0) ? abs(mA) : 0; // Only needed if A goes negative
    // double initialB = (mB < 0) ? abs(mB) : 0; // Only needed if B goes negative

    // since mA is a negative number, minus of that is positive
    return {-mA, mB};
    // return {initialA, initialB};
}

void balance_playground(){
    std::cout<< "Min Initial balance" << std::endl;

    std::vector<float> s1{10,-5,20,-15}; // A to B
    // 10  // -10 +10 
    // -5  // -5  +5
    // 20  // -25 25
    // -15 // -10 10
    auto [A, B] = balances(std::move(s1));
    std::cout << A << " " << B << std::endl;

    std::vector<float> s2{10,-25,20,-15}; // A to B
    // 10  // -10 +10 
    // -25 //  15 -15

    auto [C, D] = balances(std::move(s2));
    std::cout << C << " " << D << std::endl;

}