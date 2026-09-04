#include <stdio.h>

int main(int argc, char const *argv[])
{
    int a = 5;
    int *p = &a;
    printf("a的值为:%d,a的地址为:%p,a的大小为:%zu\n",a,&a,sizeof(a));
    printf("p的值为:%p,p的地址为:%p,p的大小为:%zu\n",p,&p,sizeof(p));
    //结果：a的值为:5,a的地址为:0x16b8fe15c,a的大小为:4
    //p的值为:0x16b8fe15c,p的地址为:0x16b8fe150,p的大小为:8
    //p的值就是a的地址，而且p只能存地址，4和8都是字节
    //8字节说明该macos操作系统是8*8=64bits，即64位操作系统
}