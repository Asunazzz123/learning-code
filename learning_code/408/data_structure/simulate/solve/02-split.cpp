#include <iostream>
#include <vector>
struct Node
{
    int data;
    Node *next;
};

int splitRecords(Node *A,Node *B,int k){
    std::vector<int> isexist(k+1,0);
    
    int len = 1;
    Node *tmp1 = A->next;
    Node *tmp2 = B;
    Node *prev = A;
    while(tmp1 != nullptr){
        if (tmp1->data <= k){
            if (isexist[tmp1->data] == 0){
                isexist[tmp1->data] = 1;
                prev = prev;
            }
            else{                
                prev->next = tmp1->next;
                tmp1->next = tmp2->next;
                tmp2->next = tmp1;
                tmp1 = prev->next;
                len++;
            }
            
        }
        tmp1 = tmp1->next;
    }

    return len;
}


int main(){
    Node p7 = Node{4,nullptr};
    Node p6 = Node{1,&p7};
    Node p5 = Node{1,&p6};
    Node p4 = Node{2,&p5};
    Node p3 = Node{3,&p4};
    Node p2 = Node{1,&p3};
    Node p1 = Node{3,&p2};
    Node A = Node{0,&p1};
    Node B = Node{0,nullptr};



    int res = splitRecords(&A,&B,4);
    std::cout << res << '\n';
}


