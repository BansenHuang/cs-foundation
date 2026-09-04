#include <stdio.h>

int main(int argc,char const *argv[]){
    int a[] = {1,2,3,4,5};
    int *p;
    p = a;
    printf("%p\n",a);
    printf("%p\n",p);
    printf("%d\n",*a);
    printf("%d\n",*p);
}