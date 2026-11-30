// 20261130
#include <iostream>



struct ListNode{
    int data;
    ListNode* next;
};

ListNode *kthFromEnd(ListNode *head,int k){
    int length = 0;
    while (head -> next != nullptr){
        length ++;
        head = head -> next;
        if (length == k){
            return head;
        }
    }
    return nullptr;
}


int main(){
    ListNode p4 = ListNode{40,nullptr};
    ListNode p3 = ListNode{30,&p4};
    ListNode p2 = ListNode{20,&p3};
    ListNode p1 = ListNode{10,&p2};
    ListNode *res = kthFromEnd(&p1,2);
    std::cout << res->data << '\n';
}

