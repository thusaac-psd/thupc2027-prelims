#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node{
    int x,y;
};
node p[3],P[3],q[3];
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
    if(x&(1<<2))
    {
        P[2].x=P[1].x+P[3].x-P[2].x;
        P[2].y=P[1].y+P[3].y-P[2].y;
    }
    if(x&(1<<3))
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
    if(P[3].x==P[1].x)
    {
        swap(P[3],P[2]);
    }
    if(abs(q[1].x-P[1].x)%abs(P[3].x-P[1].x)!=0)
    {
        return 0;
    }
    if(abs(q[1].y-P[1].y)%abs(P[3].x-P[1].x)!=0)
    {
        return 0;
    }
    int a=abs(q[1].x-P[1].x)/abs(P[3].x-P[1].x);
    int b=abs(q[1].y-P[1].y)/abs(P[3].x-P[1].x);
    return (abs(a-b)%3==0);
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