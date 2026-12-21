#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node{
    int x,y;
};
node p[3],P[3],q[3];
bool check2(int x,int y,int x1,int y1,int x2,int y2)
{
    //cout<<x<<" "<<y<<" "<<x1<<" "<<y1<<" "<<x2<<" "<<y2<<"\n";
    int z=x1*y2-x2*y1;
    if(z==0)
    {
        return 0;
    }
    int a=x*y2-y*y1,b=y*x1-x*x2;
    if(a%z!=0||b%z!=0)
    {
        return 0;
    }
    a/=z;
    b/=z;
    //cout<<a<<" "<<b<<"\n";
    return (a-b)%3==0;
}
bool check(int x)
{
    for(int i=1;i<=3;i++)
    {
        P[i]=p[i];
    }
    if(x&(1<<0))
    {
        P[1].x=P[2].x+P[3].x-P[1].x;
        P[1].y=P[2].y+P[3].y-P[1].y;
    }
    if(x&(1<<1))
    {
        P[2].x=P[1].x+P[3].x-P[2].x;
        P[2].y=P[1].y+P[3].y-P[2].y;
    }
    if(x&(1<<2))
    {
        P[3].x=P[2].x+P[1].x-P[3].x;
        P[3].y=P[2].y+P[1].y-P[3].y;
    }
    if(q[1].x-P[1].x!=q[2].x-P[2].x)
    {
        return 0;
    }
    if(q[2].x-P[2].x!=q[3].x-P[3].x)
    {
        return 0;
    }
    if(q[1].y-P[1].y!=q[2].y-P[2].y)
    {
        return 0;
    }
    if(q[2].y-P[2].y!=q[3].y-P[3].y)
    {
        return 0;
    }
    if(P[3].x==P[1].x||P[2].y==P[1].y)
    {
        swap(P[3],P[2]);
    }
    if((q[1].x-P[1].x)%(P[3].x-P[1].x)!=0)
    {
        return 0;
    }
    if((q[1].y-P[1].y)%(P[2].y-P[1].y)!=0)
    {
        return 0;
    }
    int flag1=check2(P[1].x-q[1].x,P[1].y-q[1].y,q[2].x-q[1].x,q[2].y-q[1].y,q[3].x-q[1].x,q[3].y-q[1].y);
    int flag2=check2(P[1].x-q[1].x,P[1].y-q[1].y,q[3].x-q[2].x,q[3].y-q[2].y,q[1].x-q[2].x,q[1].y-q[2].y);
    int flag3=check2(P[1].x-q[1].x,P[1].y-q[1].y,q[2].x-q[3].x,q[2].y-q[3].y,q[1].x-q[3].x,q[1].y-q[3].y);
    return flag1||flag2||flag3;
}
void solve()
{
    for(int i=1;i<=3;i++)
    {
        scanf("%lld%lld",&p[i].x,&p[i].y);
    }
    for(int i=1;i<=3;i++)
    {
        scanf("%lld%lld",&q[i].x,&q[i].y);
    }
    for(int j=0;j<8;j++)
    {
        if(check(j))
        {
            printf("YES\n");
            return;
        }
    }
    printf("NO\n");
}
signed main()
{
    int T;
    scanf("%lld",&T);
    while(T--)
    {
        solve();
    }
    return 0;
}