#include <iostream>
#include <vector>

struct ListNode{
    int data;
    ListNode *next;
};

int abs(int a){
    return a>=0 ? a: -a;
}

void removeAbsDuplicates(ListNode *head,int M){
    std::vector<int> is_exists(M+1,0);
    ListNode *prev = head;
    ListNode *cur = head->next;
    while(cur != nullptr){
        if (abs(cur->data) <= M){
            if (is_exists[abs(cur->data)] == 0){
                is_exists[abs(cur->data)] = 1;
                prev = prev->next;
                cur = cur->next;
            }
            else{
                prev->next = cur->next;
                // delete cur;
                cur = prev->next;
            }
        }
        if (abs(cur->data) > M){
            prev = prev->next;
            cur = cur->next;
        }
    }
}


int main(){
    ListNode n4 = ListNode{-3,nullptr};
    ListNode n3 = ListNode{1,&n4};
    ListNode n2 = ListNode{-1,&n3};
    ListNode n1 = ListNode{2,&n2};


    removeAbsDuplicates(&n1,2);

    ListNode *tmp = &n1;

    while (tmp->next != nullptr){
        std::cout << abs(tmp->data) << '\n';
        tmp = tmp->next;
    }
}
