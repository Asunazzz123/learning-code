#include<iostream>
#include <algorithm>


struct treeNode
{
    int data;
    treeNode *lchild;
    treeNode *rbrother;
};

int caldegree(treeNode *ptr){
    if (ptr == nullptr){
        return 0;
    }

    int deg = 0;
    int maxChildDegree = 0;
    treeNode *tmp = ptr->lchild;
    while (tmp != nullptr){
        ++deg;
        maxChildDegree = std::max(maxChildDegree, caldegree(tmp));
        tmp = tmp->rbrother;
    }
    return std::max(deg, maxChildDegree);
}


int main(){
    treeNode l3 = treeNode{1,nullptr,nullptr};
    treeNode l2 = treeNode{1,nullptr,&l3};
    treeNode l1 = treeNode{1,nullptr,&l2};
    treeNode rt = treeNode{1,&l1,nullptr};
    int res = caldegree(&rt);
    std::cout << res << '\n';
}





