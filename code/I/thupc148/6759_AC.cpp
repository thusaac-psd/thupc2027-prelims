#include <bits/stdc++.h>
using namespace std;
#define int __int128
#define pii pair<int,int>
const int N=2e5+5,P=1e9+7,inf=2e9;

int rd()
{
    int fl=1,x=0;char c=getchar();
    while(c>'9' || c<'0')
    {
        if(c=='-')
            fl=-1;
        c=getchar();
    }
    while(c<='9' && c>='0')
    {
        x=x*10+c-'0';
        c=getchar();
    }
    return x*fl;
}

struct triple
{
    pii p1,p2,p3;

    void input()
    {
        p1.first=rd();p1.second=rd();
        p2.first=rd();p2.second=rd();
        p3.first=rd();p3.second=rd();
    }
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

bool calc(triple p)
{
    triple q=p;
    q.p1.first=q.p2.first+q.p3.first-q.p1.first;
    q.p1.second=q.p2.second+q.p3.second-q.p1.second;
    if(check(q,b))
        return 1;
    q=p;
    q.p2.first=q.p1.first+q.p3.first-q.p2.first;
    q.p2.second=q.p1.second+q.p3.second-q.p2.second;
    if(check(q,b))
        return 1;
    q=p;
    q.p3.first=q.p1.first+q.p2.first-q.p3.first;
    q.p3.second=q.p1.second+q.p2.second-q.p3.second;
    if(check(q,b))
        return 1;
    return 0;
}

void solve()
{
    a.input();b.input();
    if(calc(a))
    {
        puts("Yes");
        return;
    }
    a.p1.first=a.p2.first+a.p3.first-a.p1.first;
    a.p1.second=a.p2.second+a.p3.second-a.p1.second;
    if(calc(a))
    {
        puts("Yes");
        return;
    }
    puts("No");
}

signed main()
{
    int T=rd();
    while(T--)
        solve();
    return 0;
}