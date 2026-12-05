#include <iostream>
#include <vector>


int maxLaterDifference(const std::vector<int> &A, int n){
    int minelem = std::numeric_limits<int>::max();
    int minindex = -1;
    for (int i = 0 ; i < n ; i++){
        if (A[i] < minelem){
            minelem = A[i];
            minindex = i;
        }
    }
    int semimaxelem = minelem;
    for (int j = minindex; j < n; j++){
        if (A[j] > semimaxelem){
            semimaxelem = A[j];
        }
    }

    return semimaxelem - minelem;
}

int main(){
    std::vector<int> A = {5,4,2,3};

    int res = maxLaterDifference(A,A.size());

    std::cout << res << '\n';
}


