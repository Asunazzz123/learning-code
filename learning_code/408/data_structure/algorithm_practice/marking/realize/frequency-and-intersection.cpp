#include <iostream>
#include <vector>



int mostFrequent(
    const std::vector<int> &A,
    int n,
    int M
){
    if (A.size() == 0){
        return -1;
    }

    std::vector<int> freq(M+1,0);

    for (int i = 0; i < n; i++){
        freq[A[i]]++;
    }

    // for (int i = 0; i < M+1; i++){
    //     std::cout << freq[i] << '\n';
    // }

    int max = -1;
    for (int i = 0; i < M+1; i++){
        if (freq[i] > max){
            max = freq[i];
        }

    }
    // std::cout << "max = " << max << '\n';

    for (int i = 0; i < M+1; i++){
        freq[i] -= max;
        if (freq[i] == 0){
            return i;
        }
        // std::cout << freq[i] << '\n';
    }
    return -1;
}


void printIntersection(
    const std::vector<int> &A,
    const std::vector<int> &B,
    int na,
    int nb,
    int M
){
    std::vector<int> exists(M+1,0);

    for (int i = 0; i < na; i++){
        if (exists[A[i]] == 0){
            exists[A[i]] ++;
        }
    }

    for (int j = 0; j < nb; j++){
        if (exists[B[j]] == 0){
            exists[B[j]] ++;
        }
    }

    for (int i = 0; i < M+1; i++){
        if (A[i] == 1){
            std::cout << i << '\n';
        }
    }

}


int main(){
    std::vector<int> A = {3,1,3,1,2};
    std::vector<int> B = {3,3,0,1};


    printIntersection(A,B,A.size(),B.size(),3);
    
    int res = mostFrequent(A,A.size(),3);

    std::cout << res << '\n';
}


