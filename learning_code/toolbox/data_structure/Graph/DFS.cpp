#include <iostream>
#include <vector>
#include <stack>
// 邻接表
struct TbVNode;

struct TbENode{
    TbVNode* adjvex;
    TbENode* nextarc = nullptr;
};

struct TbVNode{
    int data;
    TbENode* firstarc = nullptr;
};

struct ALGraph{
    std::vector<TbVNode> HNode;
};

void _visit(TbVNode *p){
    std::cout << p->data << '\n';
}

void DFS(TbVNode* p){
    _visit(p);
    std::queue<TbVNode*> Layer;
    TbENode* tmp = p->firstarc;
    int lsize = 0;
    while (tmp != nullptr){
        Layer.push(tmp->adjvex);
        tmp = tmp->nextarc;
        lsize ++;
    }

    for (int i = 0; i < lsize; i++){
        TbVNode* next= Layer.front();
        Layer.pop();
        BFS(next);
    }

}