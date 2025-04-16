#include <vector>
#include <iostream>

int max_prefix(std::vector<int>&& A, int x, int y){
    int result = -1;
    int nx = 0, ny = 0;

    for (int i=0; i<A.size(); i++){
        if (A[i]==x){
            nx+=1;
        }
        if (A[i]==y){
            ny+=1;
        }
        if (nx == ny) {
            result = i;
        }

    }
    return result;
}

void maxprefix_playground(){
    std::cout<< "Max Prefix" << std::endl;

    std::vector<int> s1{6,42,11,7,1,42};
    int res1 = max_prefix(std::move(s1), 7, 42);
    std::cout<< res1 << std::endl;

    std::vector<int> s2{13, 13, 1, 6};
    int res2 = max_prefix(std::move(s2), 6, 13);
    std::cout<< res2 << std::endl;

    std::vector<int> s3{100,63,1,6,2,13};
    int res3 = max_prefix(std::move(s3), 7, 42);
    std::cout<< res3 << std::endl;

}