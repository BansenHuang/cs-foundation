#include <stdio.h>

void swap_value(int a,int b){
    //传值函数
    int temp = a;
    a = b;
    b = temp;
    printf("a = %d, b = %d\n",a,b);
}

void swap_pointer(int *a,int *b){
    //传引用,交换的是a指针和b指针存储的地址而不是其指向的值
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("a = %d, b = %d\n",*a,*b);
}

int main(int argc,char const *argv[]){
    int m = 5;
    int n = 10;
    swap_value(m,n);
    printf("m = %d, n = %d\n",m,n);
    swap_pointer(&m,&n);
    printf("m = %d, n = %d\n",m,n);
}
//结果展现了传值和传引用的区别。传引用可以改源指针对应的值，传值函数则只限制在函数里
// a = 10, b = 5
// m = 5, n = 10
// a = 10, b = 5
// m = 10, n = 5