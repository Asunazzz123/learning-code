#include<iostream>
#include<vector>


int MiddleElem(
    const std::vector<int> &l1,
    const std::vector<int> &l2,
    int n
){  
    int index1 = 0;
    int index2 = 0;

    int res = 0;
    while (index1+index2 <=n){
        if (l1[index1]<l2[index2]) index1 ++;
        if (l2[index2]<l1[index1]) index2 ++;

        if (l1[index1] == l2[index2]){
            index1++;
            index2++;
        }
    }
    res = l1[index1]<=l2[index2] ? l1[index1] : l2[index2];
    return res;
}


int main(){
    std::vector<int> l1 = {1,2,3,4};
    std::vector<int> l2 = {2,3,4,5};

    int mid = MiddleElem(l1,l2,l1.size());

    std::cout << mid << '\n';
}



