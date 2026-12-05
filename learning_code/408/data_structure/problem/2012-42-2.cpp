// 2026-12-3 二刷

#include<iostream>
#include<cassert>

struct Node{
    int id;
    char data;
    int next;
};


struct LinkList{
    Node* node;
    int head;
};

/*
静态链表reverse
*/
void reverseLinklist(LinkList &list){
    int prev = -1;
    int cur = list.head;

    while (cur != -1)
    {
        int next = list.node[cur].next;
        list.node[cur].next = prev;
        prev = cur;
        cur = next;
    }
    list.head = prev;
}



int ShareIndex(
    LinkList &l1,
    LinkList &l2
){  
    reverseLinklist(l1);
    reverseLinklist(l2);

    int cur1 = l1.head;
    int cur2 = l2.head;

    while (l1.node[cur1].data == l2.node[cur2].data){
        cur1++;
        cur2++;
    }

    return cur1;
}



int main(){
    Node pool[] = {{2, 'B', 1}, {3, 'C', -1}, {1, 'A', 0}};
    LinkList list{pool, 2}; // A -> B -> C (2 -> 0 -> 1)

    reverseLinklist(list);

    assert(list.head == 1);
    assert(pool[1].next == 0);
    assert(pool[0].next == 2);
    assert(pool[2].next == -1);

    for (int cur = list.head; cur != -1; cur = list.node[cur].next) {
        std::cout << list.node[cur].data;
    }
    std::cout << '\n';
}








