#include <stdio.h>

#define MAXSIZE 5

typedef int ElemType;

typedef struct 
{
    ElemType data[MAXSIZE];
    int length;
}SeqList;


//顺序表初始化
void initSeqList(SeqList *L){
    L->length = 0;
}

//在尾部添加元素
int appendElem(SeqList *L, ElemType e){
    if (L->length >= MAXSIZE){
        printf("顺序表已满\n");
        return 0;
    }
    L->data[L->length] = e;
    L->length++;
    return 1;
}

//遍历
void listElem(SeqList *L){
    for (int i=0; i < L->length; i++){
        printf("%d ",L->data[i]);
    }
    printf("\n");
}

//插入元素,pos这里是从1开始的插入位置，不是索引
int insertElem(SeqList *L, int pos, ElemType e){
    if (L->length>=MAXSIZE){
        printf("表已经满了\n");
        return 0;
    }
    // ｜｜符号有“短路求值”特性，左边为真则直接判断为真，不会看右边。|是按位或，关注二进制位，会强行计算右边的表达式，然后将两个数的每一位进行or运算
    if (pos < 1 || pos > L->length){
        printf("插入位置错误\n");
        return 0;
    }
    if (pos <= L->length){
        for (int i = L->length-1; i >= pos-1; i--){
            L->data[i+1] = L->data[i];
        }
        L->data[pos-1] = e;
        L->length++;

    }
    return 1;
}

//删除元素
int deleteElem(SeqList *L, int pos, ElemType *e){
    if (L->length>MAXSIZE || L->length <= 0){
        printf("表的长度不合理\n");
        return 0;
    }
    if (pos < 1 || pos > L->length){
        printf("删除位置错误\n");
        return 0;
    }
    if (pos <= L->length){
        *e = L->data[pos-1];
        for (int i = pos; i <= L->length-1; i++){
            L->data[i-1] = L->data[i];
        }
        L->length--;
    }
    return 1;
}

//查找元素
int findElem(SeqList *L, ElemType e){
    for (int i = 0;i < L->length;i++){
        if (L->data[i]==e){
            return i+1;
        }
    }
    return 0;
}

int main(int argc, char const *argv[]){
    SeqList s;
    initSeqList(&s);
    printf("长度为%d\n",s.length);
    printf("data占用内存为%zu\n",sizeof(s.data));
    appendElem(&s,12);
    appendElem(&s,23);
    listElem(&s);
    insertElem(&s,2,18);
    listElem(&s);
    ElemType e;
    deleteElem(&s,2,&e);
    printf("被删除的数为:%d\n",e);
    listElem(&s);
    int res = findElem(&s,23);
    printf("找到的位置为:%d\n",res);
    return 0;
}
