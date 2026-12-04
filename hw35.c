#include <stdio.h>

int main()
{
    float d[3]={1.2,3,4};
    int D[2][3]={{2,3,4},{5,6,7}};
    printf("d0=%f,D00=%d\n",d[0],D[0][0]);
    d[0]=23;
    printf("d0=%f,D11=%d\n",d[0],D[1][1]);
    D[1][1]=10;
    printf("d0=%f,D11=%d\n",d[0],D[1][1]);
    return 0;
}