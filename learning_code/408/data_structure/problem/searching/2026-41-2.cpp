#include <iostream>
#include <vector>

struct BSTNode{
    int data;
    BSTNode *left;
    BSTNode *right;
};

int abs(int a, int b){
    return a>=b ? a-b: b-a;
}

int searchX(BSTNode *root, int k){
    std::vector<int> MinDiffElem;
    int min_diff = std::numeric_limits<int>::max();
    while(root != nullptr){
        int diff = abs(k,root->data);
        if (min_diff > diff){
            min_diff = diff;
            MinDiffElem.clear();
            MinDiffElem.push_back(root->data);
        }
        if (min_diff == diff){
            MinDiffElem.push_back(root->data);
        }

        if (root->data == k){
            break;
        }

        if (root->data < k){
            root = root -> right;
        }
        if (root->data > k){
            root = root -> left;
        }
    }
    return min_diff;
}





