#include <iostream>

struct ListNode
{
    int val;
    ListNode *next;
};

// 三指针反转链表
ListNode *reverseLinkList(ListNode *head){
    ListNode *cur = head;
    ListNode *prev = nullptr;
    while(cur!=nullptr){
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

/*
实现思路:
1. 反转链表为从低位向高位排列
2. 逐位加法，保留进位
3. 后移指针，保留更长的指针
4. 再将链表反转回从高位向低位排列
*/
ListNode *addList(ListNode *l1, ListNode *l2){
    ListNode *nl1 = reverseLinkList(l1);
    ListNode *tmp1 = nl1;
    ListNode *nl2 = reverseLinkList(l2);
    ListNode *tmp2 = nl2;
    int carry = 0;
    int len1 = 0;
    int len2 = 0;
    while (nl1 != nullptr && nl2 != nullptr){
        int val1 = nl1!=nullptr? nl1->val: 0;
        int val2 = nl2!=nullptr? nl2->val: 0;
        int add = val1 + val2 + carry;

        if (nl1 != nullptr){
            nl1->val = add > 9? add-10: add;
            nl1 = nl1->next;
            len1++;
        }
        if (nl2 != nullptr){
            nl2->val = add > 9? add-10: add;
            nl2 = nl2->next;
            len2++;
        }
        carry = add > 9? 1 : 0;
    }
    ListNode *res;
    if (len1>=len2){
        res = reverseLinkList(tmp1);
    }
    else{
        res = reverseLinkList(tmp2);
    }


    return res;
}


int main(){
    ListNode L13 = ListNode{3,nullptr};
    ListNode L12 = ListNode{4,&L13};
    ListNode L11 = ListNode{2,&L12};
    ListNode L10 = ListNode{7,&L11};

    ListNode L22 = ListNode{4,nullptr};
    ListNode L21 = ListNode{6,&L22};
    ListNode L20 = ListNode{5,&L21};


    ListNode *res = addList(&L10,&L20);

    while (res!=nullptr){
        std::cout << res->val;
        res = res->next;
    }
    std::cout << '\n';
}
