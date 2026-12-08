#include <iostream>
#include <vector>


int firstMissingPositive(const std::vector<int> &A, int n){
    std::vector<int> is_exists(n,0);

    for (int i = 0; i < n; i++){
        if (A[i] > 0 && A[i] < n){
            is_exists[A[i]] = 1;
        }
    }
    for (int i = 1; i < n; i++){
        if (is_exists[i] == 0){
            return i;
        }
    }
    return n;
}

int main(){
    std::vector<int> A = {-2,7,8};

    int res = firstMissingPositive(A,A.size());

    std::cout << res << '\n';

}


