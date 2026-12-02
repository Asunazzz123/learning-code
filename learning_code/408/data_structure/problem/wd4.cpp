#include <iostream>

struct BiTNode
{
    int data;
    BiTNode *lchild;
    BiTNode *rchild;
};

bool isSymmetry_traversal(BiTNode *t1, BiTNode *t2){
    if (t1 == nullptr || t2 == nullptr){
        return t1==t2;
    }
    return isSymmetry_traversal(t1->rchild,t2->lchild) && isSymmetry_traversal(t1->lchild,t2->rchild);
}

bool isSymmetry(BiTNode *t1, BiTNode *t2){
    return isSymmetry_traversal(t1,t2);
}
