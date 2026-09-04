#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 10

typedef int ElemType;

typedef struct 
{
    ElemType *data;
    int length;
}SeqList;

//动态分配内存版本的SeqList结构体初始化
SeqList* initList(){
    SeqList *l = (SeqList *)malloc(sizeof(SeqList));
    l->data = (ElemType *)malloc(MAXSIZE*sizeof(ElemType));
    l->length = 0;
    return l;
}

int main(int argc,char const *argv){

}
