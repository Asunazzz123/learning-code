#include<iostream>


struct edgeNode
{
    int index;
    int val;
    edgeNode *next;
};


struct vertexNode
{
    int index;
    edgeNode *ehead;
    vertexNode *next;
};


int indegree(vertexNode *head,int v){
    int indeg = 0;

    for (;head!=nullptr;head = head->next){
        for (edgeNode *eptr = head->ehead;eptr!=nullptr;eptr = eptr->next){
            if (eptr->index == v){
                indeg ++;
            }
        }
    }
    return indeg;
}



