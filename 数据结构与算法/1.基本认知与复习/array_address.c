#include <stdio.h>

int main(int argc, char const *argv[])
{
    //数组的地址是第0个元素的地址
    int a[] = {1,2,3,4,5};
    printf("%p\n",&a);
    printf("%p\n",&a[0]);
}
