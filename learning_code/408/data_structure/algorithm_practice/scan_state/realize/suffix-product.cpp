#include<iostream>
#include<vector>


void suffixMaxProduct(
    const std::vector<int> &A,
    std::vector<int> &res,
    int n
){
    int maxpositive = 0;
    int minnegative = std::numeric_limits<int>::min();

    for (int x: A){
        if (x > 0 && x > maxpositive){
            maxpositive = x;
        }
        if (x < 0 && x > minnegative){
            minnegative = x;
        }
    }

    for (int i = 0; i < n; i++){
        if (A[i] > 0){
            res[i] = A[i] * maxpositive;
        }
        else{
            res[i] = A[i] * minnegative;
        }
    }

}



int main(){
    std::vector<int> A = {1,4,-9,6};
    std::vector<int> res(A.size());
    suffixMaxProduct(A,res,A.size());

    for (int x: res){
        std::cout << x << '\n';
    }

    
}


