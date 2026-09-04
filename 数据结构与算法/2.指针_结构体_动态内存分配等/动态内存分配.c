#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct 
{
    int x;
    int y;
}pointer;


int main(int argc,char const *argv[]){
    char *s;
    s = (char *)malloc(10);
    strcpy(s,"hello");
    printf("%s\n",s);
    free(s);

    pointer *p;
    p = (pointer *)malloc(sizeof(pointer));
    p->x = 10;
    p->y = 20;
    printf("%d,%d\n",p->x,p->y);
    free(p);
    return 0;
}