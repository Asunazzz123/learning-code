#include <iostream>
#include <vector>


int _max(int a,int b){
    return a>=b?a:b;
}

int _min(int a,int b){
    return a<=b?a:b;
}

void maxAcross(
    const std::vector<int> &A,
    int n,
    std::vector<int> &res
){

    int leftMax = std::numeric_limits<int>::min();
    int rightMax = std::numeric_limits<int>::min();
    int leftMin = std::numeric_limits<int>::max();
    int rightMin = std::numeric_limits<int>::min();

    std::vector<int> lMax;
    std::vector<int> rMax;
    std::vector<int> lMin;
    std::vector<int> rMin;

    for (int i = 1; i < n-1; i++){
        leftMax = _max(leftMax,A[i-1]);
        leftMin = _min(leftMin,A[i-1]);

        lMax[i] = leftMax;
        lMin[i] = leftMin;

    }

    for (int j = n-3; j > 0; j--){
        rightMax = _max(rightMax,A[j+1]);
        rightMin = _max(rightMin,A[j+1]);

        rMax[j] = rightMax;
        rMin[j] = rightMin;
    }

    for (int i = 1; i < n-1; i++){
        res[i] = _max(lMax[i]*rMax[i],lMin[i]*rMin[i]);
    }

}
