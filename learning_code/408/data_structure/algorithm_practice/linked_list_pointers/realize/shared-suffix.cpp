// 20261130

#include <iostream>


struct ListNode
{
    int data;
    ListNode* next;
};


ListNode *firstCommon(ListNode *head1, ListNode *head2){
    ListNode *ptr1 = head1;
    ListNode *ptr2 = head2;

    while (ptr1 != ptr2){
        ptr1 = ptr1 ? ptr1->next : head2;
        ptr2 = ptr2 ? ptr2->next : head1;
    }
    return ptr1;
}

int main(){
    ListNode p4 = ListNode{8,nullptr};
    ListNode p3 = ListNode{7,&p4};
    ListNode p2a = ListNode{2,&p3};
    ListNode p1a = ListNode{1,&p2a};
    ListNode p1b = ListNode{3,&p3};


    ListNode *res = firstCommon(&p1a,&p1b);
    if (res != nullptr){
        std::cout << res->data << '\n';
    } else{
        std::cout << "No common node\n";
    }
}