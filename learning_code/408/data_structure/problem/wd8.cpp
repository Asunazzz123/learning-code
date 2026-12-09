#include <iostream>

struct Node
{
    char data;
    Node* next;
};

Node* reverse(Node* head){
    Node* prev = nullptr;
    Node* cur = head;

    while (cur != nullptr){
        Node* rear = cur->next;
        cur->next = prev;
        prev = cur;
        cur = rear;
    }
    return prev;
}


bool isSymmetric(Node* head, int n){
    Node* fast = head;
    Node* slow = head;
    while(fast != nullptr && fast->next != nullptr){
        fast = fast->next->next;
        slow = slow->next;
    }
    if (fast!=nullptr){
        slow = slow->next;
    }
    Node* back = reverse(slow);
    Node* front = head;

    while (back!=nullptr){
        if(front->data != back->data){
            return false;
        }
        front = front->next;
        back = back->next;
    }
    return true;
}



int main(){
    Node p5 = Node{'c',nullptr};
    Node p4 = Node{'b',&p5};
    Node p3 = Node{'a',&p4};
    Node p2 = Node{'b',&p3};
    Node p1 = Node{'c',&p2};

    bool res = isSymmetric(&p1,5);

    std::cout << res << '\n';
}

