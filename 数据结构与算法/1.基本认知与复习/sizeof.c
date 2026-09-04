#include <stdio.h>

int main(int argc, char const *argv[])
{
    //数组的地址是第0个元素的地址
    int a[] = {1,2,3,4,5};
    //zu是获取元素在内存中占用的字节数
    printf("%zu\n",sizeof(a[0]));
    printf("%zu\n",sizeof(a));

    //动态获取数组长度从而实现遍历
    for (int i = 0; i < sizeof(a)/sizeof(a[0]);i++){
        printf("%d\n",a[i]);
    }
}
