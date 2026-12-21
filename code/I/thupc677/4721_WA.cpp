#include<bits/stdc++.h>
using namespace std;
int s[5],f[5];
int main()
{
    int T;
    scanf("%d",&T);
    while(T--)
    {
        int x1,x2,x3,y1,y2,y3,X1,X2,X3,Y1,Y2,Y3,flag=1;
        scanf("%d%d%d%d%d%d%d%d%d%d%d%d",&x1,&y1,&x2,&y2,&x3,&y3,&X1,&Y1,&X2,&Y2,&X3,&Y3);
        s[1]=(x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
        s[2]=(x2-x3)*(x2-x3)+(y2-y3)*(y2-y3);
        s[3]=(x1-x3)*(x1-x3)+(y1-y3)*(y1-y3);
        f[1]=(X1-X2)*(X1-X2)+(Y1-Y2)*(Y1-Y2);
        f[2]=(X2-X3)*(X2-X3)+(Y2-Y3)*(Y2-Y3);
        f[3]=(X1-X3)*(X1-X3)+(Y1-Y3)*(Y1-Y3);
        sort(s+1,s+4);
        sort(f+1,f+4);
        for(int i=1;i<=3;i++)
            if(s[i]!=f[i])
            {
                puts("No");
                flag=0;
            }
        if(flag)
            puts("Yes");
    }
}