#pragma GCC optimize("Ofast")
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+500;

struct node
{
    int x,y;

    void in()
    {
        cin>>x>>y;
    }

    friend node operator-(node a,node b)
    {
        return (node){a.x-b.x,a.y-b.y};
    }

    friend int operator==(node a,node b)
    {
        return a.x==b.x&a.y==b.y;
    }

    node mk(node a)
    {
        return (node){(a.x-x),(a.y-y)};
    }
}u1,u2,u3,v1,v2,v3;

int T;

int mod(int x,int y)
{
    if(abs(x)%abs(y)>0)return 1;
    return 0;
}

int chk(node u,node a,node b)
{
    int p=a.y*u.x-a.x*u.y,q=b.x*a.y-b.y*a.x,k2=0;
    if(q==0&&p!=0)return 1;
    if(mod(p,q))return 1;
    if(q==0)k2=0;else k2=p/q;
    

    int r=u.y-k2*b.y,f=a.y,k1=0;
    if(f==0)r=u.x-k2*b.x,f=a.x;
    if(mod(r,f))return 1;
    k1=r/f;
    
    // cout<<u.x<<' '<<u.y<<' '<<a.x<<' '<<a.y<<' '<<b.x<<' '<<b.y<<'\n';
    // cout<<k1<<' '<<k2<<'\n';
    return mod(k1-k2,3);
}

node sol(node a,node b,node c)
{
    return (node){b.x+c.x-a.x,b.y+c.y-a.y};
}

int check(node a,node b)
{
    node x=u1.mk(u2),y=u1.mk(u3);
    if(x==a&&y==b)return 0;
    if(x==a&&y==a)return 0;
    
    x=u2.mk(u1),y=u2.mk(u3);
    if(x==a&&y==b)return 0;
    if(x==a&&y==a)return 0;

    x=u3.mk(u2),y=u3.mk(u1);
    if(x==a&&y==b)return 0;
    if(x==a&&y==a)return 0;
    return 1;
}

int solve()
{
    u1.in();u2.in();u3.in();
    v1.in();v2.in();v3.in();
    if(chk(v1-u1,u2-u1,u3-u1))return 0;
    if(chk(v2-u2,u1-u2,u3-u2))return 0;
    if(chk(v3-u3,u2-u3,u1-u3))return 0;
    if(check(v1.mk(v2),v1.mk(v3))&&check(sol(v1,v2,v3).mk(v2),sol(v1,v2,v3).mk(v3)))return 0;
    return 1;
}

main()
{
    // freopen("in.txt","r",stdin);
    cin>>T;
    while(T--)cout<<(solve()?"yes\n":"no\n");
}