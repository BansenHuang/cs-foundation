#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;
 
typedef struct node
{
    ElemType data;
    struct node *next;   
}Node;

//初始化
Node* initList(){
    Node *head = (Node*)malloc(sizeof(Node));
    head->data = 0;
    head->next = NULL;
    return head;
}

//快慢指针
int findnodeFS(Node *l,int k){
    Node *fast = l->next;
    Node *slow = l->next;
    for (int i = 0; i < k; i++){
        fast = fast->next;
    }
    while (fast != NULL)
    {
        fast = fast->next;
        slow = slow->next;
    }
    printf("倒数第%d个节点值为:%d\n",k,slow->data);
    return 1;    
}

//尾插法，先移动到尾节点，再插入在尾部
Node* get_tail(Node *l){
    Node *p = l;
    while (p->next != NULL)
    {
        p = p->next;
    }
    return p;
}

//尾插法
Node* insertTail(Node *tail,ElemType e){
    Node *p = (Node*)malloc(sizeof(Node));
    p->data = e;
    tail->next = p;
    p->next = NULL;
    //这里返回尾节点的目的是，接下来要继续插入尾节点的话可以直接从最新的tail开始，不用反复get_tail
    return p;
}

//释放链表（保留头节点）
void freeList(Node *l){
    Node *p = l->next;
    while (p!=NULL)
    {
        Node *q = p->next;
        free(p);
        p = q;
    }
    l->next = NULL;
}

//遍历。不包含头节点。头插法的顺序和排列的顺序是相反的
void listNode(Node *l){
    Node *p = l->next;
    while (p != NULL)
    {
        printf("%d ",p->data);
        p = p->next;
    }
    printf("\n");
}

//获取链表长度，这里的长度是不包含头节点的，如果要把头节点包含进去就让p初始化为l
int listLength(Node *l){
    Node *p = l->next;
    int length = 0;
    while (p!=NULL)
    {
        p = p->next;
        length++;
    }
    return length;
}

int main(int argc,char const *argv[]){
    Node* listhead = initList();
    printf("该节点的值为%d\n",listhead->data);
    Node *tail = get_tail(listhead);
    tail = insertTail(tail,1);
    tail = insertTail(tail,2);
    tail = insertTail(tail,3);
    tail = insertTail(tail,4);
    tail = insertTail(tail,5);
    tail = insertTail(tail,6);
    findnodeFS(listhead,3);
    listNode(listhead);
    freeList(listhead);
    printf("链表长度为:%d\n",listLength(listhead));
    free(listhead);
    return 0;
}

