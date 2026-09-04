#include <stdio.h>

//结构体
struct point
{
    //表示坐标
    int x;
    int y;
};

struct point createPoint(int x,int y){
    struct point temp;
    temp.x = x;
    temp.y = y;
    return temp;
}

//类型定义
typedef struct 
{
    int x;
    int y;
    int z;
}newpoint;


int main(int argc,char const *argv[]){
    struct point p = createPoint(5,10);
    struct point *pp = &p;
    pp->x = 5;
    pp->y = 10;
    printf("p里的x:%d,p里的y:%d\n",p.x,p.y);

    newpoint newp;
    newp.x = 1;
    newp.y = 2;
    newp.z = 3;
    printf("newp里的x:%d,newp里的y:%d,newp里的z:%d\n",newp.x,newp.y,newp.z);
}
