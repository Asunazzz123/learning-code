#include <iostream>
#include <vector>

/*
    Boyer-Moore 投票算法

    通过锚定最大者，如果遍历遇到非主元就减票，遇到主元就加票，从而得到最大的元素
*/
bool MajorityElement(
    const std::vector<int> &A,
    int n,
    int &answer
){
    int votes= 0;
    int majorelem = 0;
    for (int x: A){
        if (votes == 0){
            majorelem = x;
        }
        if (x == majorelem){
            votes ++;
        }
        else{
            votes --;
        }
    }
    answer = majorelem;
    return (votes >= n/2);
}

int main(){
    std::vector<int> A = {5,1,5,2,5};
    int answer;
    bool res = MajorityElement(A,A.size(),answer);

    std::cout << res << answer << '\n';
}


