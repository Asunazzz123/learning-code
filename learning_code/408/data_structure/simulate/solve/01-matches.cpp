#include <iostream>
#include <vector>




int countMatches(
    const std::vector<int> &A,
    int m,
    const std::vector<int> &B,
    int n,
    int d
){
    int match = 0;
    for (int i = 0; i < m; i++){
        for (int j = 0; j < n; j++){
            if (A[i] - B[j] <= d || A[i] - B[j] >= -d){
                match ++;
            }
        }
    }
    return match;
}


int main(){
    std::vector<int> A = {2,2};
    std::vector<int> B = {2,2,2};

    int res = countMatches(A,A.size(),B,B.size(),0);
    std::cout << res << '\n';
}