#include <iostream>
#include <vector>

/*
成块上浮
*/

void sortList(std::vector<int> &a){
    int n = a.size();
    int i = n%2? n-1: n-2;
    int sq = 1;
    int tmp;

    while (i>1){
        tmp = a[i-1];
        // 上浮块
        for (int j = 0; j < sq; j++){
            a[i+j-1] = a[i+j];
        }
        a[i+sq-1] = tmp;
        i -= 2;
        sq++;
    }

}


int main(){
    std::vector<int> a = {1,2,3,4,5};
    std::vector<int> b = {1,2,3,4};
    sortList(a);
    sortList(b);
    for (int x : b){
        std::cout << x;
    }
    std::cout << '\n';
}


