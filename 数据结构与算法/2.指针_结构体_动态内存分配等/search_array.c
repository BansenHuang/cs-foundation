#include <stdio.h>

int main(int argc,char const *argv[]){
    int a[] = {1,2,3,4,5};
    int *p;
    p = a;
    //两种遍历方法
    //索引方法
    for (int i = 0; i < sizeof(a)/sizeof(a[0]); i++){
        printf("%d\n",a[i]);
    }
    //指针方法
    for (int i = 0; i < sizeof(a)/sizeof(a[0]); i++){
        printf("%d\n",*(p+i));
    }
}