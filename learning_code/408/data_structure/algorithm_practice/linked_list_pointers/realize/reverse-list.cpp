// 20261130

#include<iostream>

struct ListNode
{
    int data;
    ListNode* next;
};

void reverseList(ListNode *head){
    ListNode *cur = head->next;
    ListNode *prev = nullptr;
    while(cur != nullptr){
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    head->next = prev;
}



int main(){
    ListNode p4 = ListNode{4,nullptr};
    ListNode p3 = ListNode{3,&p4};
    ListNode p2 = ListNode{2,&p3};
    ListNode p1 = ListNode{1,&p2};
    ListNode head = ListNode{-1,&p1};
    reverseList(&head);
    for (ListNode *ptr = head.next; ptr != nullptr; ptr = ptr->next) {
        std::cout << ptr->data;
    }
    std::cout << '\n';
}