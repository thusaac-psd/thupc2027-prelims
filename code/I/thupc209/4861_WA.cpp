#include <bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Rev(i,a,b) for(int i=a;i>=b;i--)
using namespace std;

using ll = long long;

bool divi(ll x, ll y, ll& res)
{
    if(x%y!=0) return false;
    res=x/y; return true;
}

bool check(ll u1,ll v1,ll u2,ll v2)
{
    ll u=u2-u1;
    ll v=v2-v1;
    if(abs(u)+abs(v)==1) return true;
    if(u==1&&v==-1) return true;
    if(u==-1&&v==1) return true;
    return false;
}

bool Mian()
{
    ll x0, y0, x1, y1, x2, y2;
    cin>>x0>>y0>>x1>>y1>>x2>>y2;

    ll a0,b0,a1,b1,a2,b2;
    cin>>a0>>b0>>a1>>b1>>a2>>b2;

    x1-=x0; y1-=y0;
    x2-=x0; y2-=y0;
    a0-=x0; b0-=y0;
    a1-=x0; b1-=y0;
    a2-=x0; b2-=y0;

    ll W=x1*y2-x2*y1;

    ll u0, v0, u1, v1, u2, v2;

    if(!divi(y2*a0-y1*b0,W,u0)) return false;
    if(!divi(-x2*a0+x1*b0,W,v0)) return false;
    assert(x1*u0+y1*v0==a0 && x2*u0+y2*v0==b0);

    if(!divi(y2*a1-y1*b1,W,u1)) return false;
    if(!divi(-x2*a1+x1*b1,W,v1)) return false;

    if(!divi(y2*a2-y1*b2,W,u2)) return false;
    if(!divi(-x2*a2+x1*b2,W,v2)) return false;

    u1-=u0; v1-=v0;
    u2-=u0; v2-=v0;

    if(!check(0,0,u1,v1)) return false;
    if(!check(0,0,u2,v2)) return false;
    if(!check(u1,v1,u2,v2)) return false;

    // cerr<<u0<<' '<<v0<<' '<<u1<<' '<<v1<<' '<<u2<<' '<<v2<<'\n';

    // if(abs(u1)+abs(v1)!=1) return false;
    // if(abs(u2)+abs(v2)!=1) return false;

    if((u0-v0-0)%3!=0) return false;
    if((u1-v1-1)%3!=0) return false;
    if((u2-v2-2)%3!=0) return false;

    return true;

    // if(u1==1&&v1==0&&u2==0&&v2==1) return true;
    // if(u1==0&&v1==1&&u2==-1&&v2==0) return true;
    // if(u1==-1&&v1==0&&u2==0&&v2==-1) return true;
    // if(u1==0&&v1==-1&&u2==1&&v2==0) return true;

    // return false;
}

int main()
{
    // freopen("1.in", "r", stdin);

    int T=1;
    cin>>T;
    while(T--) {
        cout<<(Mian()?"Yes\n":"No\n");
    }
    return 0;
}