#include <iostream>
#include <limits>

struct BiTNode
{
    int weight;
    BiTNode *left;
    BiTNode *right;
};


int min_(int a,int b){
    return a>=b ? b: a;
}

int traversalSum(BiTNode *root){
    int left = 0;
    int right = 0;
    if (root->left!=nullptr){
        left = traversalSum(root->left);
    }
    if (root->right!=nullptr){
        right = traversalSum(root->right);
    }
    if (root->left==nullptr && root->right== nullptr){
        return root->weight;
    }
    return left+right;
}

void traversalSubtree(BiTNode *root, std::vector<int> &cut){
    cut.push_back(traversalSum(root));
    if (root->left != nullptr){
        traversalSubtree(root->left, cut);
    }
    if (root->right != nullptr){
        traversalSubtree(root->right, cut);
    }
}


int minCutDiff(BiTNode *root){
    int total = 0;
    BiTNode * tmp1 = root;
    total = traversalSum(tmp1);

    std::vector<int> cut;
    BiTNode * tmp2 = root;
    traversalSubtree(tmp2,cut);

    int min = std::numeric_limits<int>::max();

    for (int x: cut){
        int curmin = min_(x,total - x);
        if (curmin < min){
            min = curmin;
        }
    }
    return min;
}

