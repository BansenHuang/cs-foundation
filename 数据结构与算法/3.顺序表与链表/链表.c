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

//头插法
void insertHead(Node *l,ElemType e){
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = e;
    p->next = l->next;
    l->next = p;
}

//尾插法，先移动到尾节点，再插入在尾部
Node* get_tail(Node *l){
    Node *p = l->next;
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

//在指定位置插入
int insertNode(Node *l,int pos,ElemType e){
    Node *p = l; 
    int i = 0;
    //要让p先到达插入位置的前一个节点（前驱节点），i++到不能循环就说明i到了pos-1
    while (i<pos-1){
        p = p->next;
        i++;
        if (p == NULL){
            return 0;
        }
    }
    //此时p到了正确的位置前面的那个节点，就可以在p后面创建新的节点了
    Node *q = (Node *)malloc(sizeof(Node));
    q->data = e;
    q->next = p->next;
    p->next = q;
    return 1;

}

//删除节点，先用p找到要删除的前驱节点，用q标记要删除的节点，让这个前驱节点指向q的下一个节点，然后释放q
int deleteNode(Node *l,int pos){
    Node *p = l;
    int i = 0;
    while (i<pos-1)
    {
        p = p->next;
        i++;
        if (p == NULL){
            return 0;
        }
    }
    if (p->next == NULL){
        printf("要删除的位置有误\n");
        return 0;
    }
    Node *q = p->next;
    p->next = q->next;
    free(q);
    return 1;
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

int main(int argc,char const *argv[]){
    Node* listhead = initList();
    printf("该节点的值为%d\n",listhead->data);
    insertHead(listhead,2);
    insertHead(listhead,4);
    listNode(listhead);
    Node *tail = get_tail(listhead);
    tail = insertTail(tail,8);
    tail = insertTail(tail,10);
    listNode(listhead);
    insertNode(listhead,3,12);
    listNode(listhead);
    deleteNode(listhead,3);
    listNode(listhead);
    printf("链表长度为:%d\n",listLength(listhead));
    freeList(listhead);
    free(listhead);
    return 0;
}

