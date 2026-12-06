#include<iostream>
#include<vector>
#include<queue>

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


void _visit(TbVNode* p){
    std::cout << p->data << std::endl;
}

void BFS(TbVNode* p){


}



