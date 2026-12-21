#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
const int N=2e5+5,P=1e9+7,inf=2e9;

struct triple
{
    pii p1,p2,p3;
}a,b;

bool check(triple x,triple y)
{
    if(x.p1.first-x.p2.first!=y.p1.first-y.p2.first)
        return 0;
    if(x.p1.second-x.p2.second!=y.p1.second-y.p2.second)
        return 0;
    if(x.p3.first-x.p2.first!=y.p3.first-y.p2.first)
        return 0;
    if(x.p3.second-x.p2.second!=y.p3.second-y.p2.second)
        return 0;
    int a[4],b[4],c[4];
    a[1]=x.p1.first-x.p2.first;a[2]=x.p1.first-x.p3.first;a[3]=y.p1.first-x.p1.first;
    b[1]=x.p1.second-x.p2.second;b[2]=x.p1.second-x.p3.second;b[3]=y.p1.second-x.p1.second;
    if(!a[1])
        c[1]=a[1],c[2]=a[2],c[3]=a[3];
    else if(!b[1])
        c[1]=b[1],c[2]=b[2],c[3]=b[3];
    else
    {
        int v1=a[1],v2=b[1];
        for(int i=1;i<=3;i++)
        {
            a[i]*=v2;
            b[i]*=v1;
        }
        for(int i=1;i<=3;i++)
            c[i]=a[i]-b[i];    
    }
    if(c[3]%c[2])
        return 0;
    int ansy=c[3]/c[2],ansx;
    if(a[1])
    {
        if((a[3]-ansy*a[2])%a[1])
            return 0;
        ansx=(a[3]-ansy*a[2])/a[1];
    }
    else
    {
        if((b[3]-ansy*b[2])%b[1])
            return 0;
        ansx=(b[3]-ansy*b[2])/b[1];
    }
    if((ansx-ansy)%3)
        return 0;
    return 1;
}

void solve()
{
    scanf("%d%d%d%d%d%d",&a.p1.first,&a.p1.second,&a.p2.first,&a.p2.second,&a.p3.first,&a.p3.second);
    scanf("%d%d%d%d%d%d",&b.p1.first,&b.p1.second,&b.p2.first,&b.p2.second,&b.p3.first,&b.p3.second);
    if(check(a,b))
    {
        puts("Yes");
        return;
    }
    a.p1.first=a.p2.first+a.p3.first-a.p1.first;
    a.p1.second=a.p2.second+a.p3.second-a.p1.second;
    if(check(a,b))
        puts("Yes");
    else
        puts("No");
}

signed main()
{
    int T;
    scanf("%lld",&T);
    while(T--)
        solve();
    return 0;
}