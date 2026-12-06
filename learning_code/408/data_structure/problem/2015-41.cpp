#include<iostream>
#include<vector>

struct node
{
    int data;
    node* next;
};

int abs(int a){
    return a>=0?a:-a;
}



void DeleteSameNode(node* head, int n){
    std::vector<bool> samenode(n+1 , false);
    node* tmp = head;
    while (tmp -> next != nullptr)
    {
        node* target = tmp -> next;
        int val = abs(tmp -> data);
        if (!samenode[val]){
            samenode[val] = true;
            tmp = tmp -> next;
        }
        else{
            tmp -> next = target -> next;
            delete target;
        }
    }
}


int main(){
    node p3 = node{3,nullptr};
    node p2 = node{2,&p3};
    node p1 = node{1,&p2};
    node head = node{0,&p1};
    DeleteSameNode(&head,3);

    node *ptr = &p1;
    while (ptr!=nullptr){
        std::cout << ptr->data;
        ptr = ptr->next;
    }

    std::cout << '\n';
}

