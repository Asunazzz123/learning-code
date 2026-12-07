#include <iostream>
#include <algorithm>

struct BiTNode
{
    int data;
    BiTNode* left;
    BiTNode* right;
};


int abs(int a){
    return a>=0 ? a : -a;
}


er
int balanced_height(BiTNode* r){
    if (r == nullptr){
        return 0;
    }

    int left_height = balanced_height(r->left);
    if (left_height == -1){
        return -1;
    }

    int right_height = balanced_height(r->right);
    if (right_height == -1){
        return -1;
    }


    // 通过高度差直接退出，不再通过bool 再次进行递归
    if(abs(left_height-right_height) > 1){
        return -1;
    }

    return left_height >= right_height ? 1+left_height : 1+right_height;
}


bool is_balance(BiTNode* r){
    return balanced_height(r) >= 0;
}






