#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

int calc(ll ax,ll ay,ll bx,ll by,ll cx,ll cy,ll dx,ll dy,ll ex,ll ey,ll fx,ll fy)
{
    bx-=ax,by-=ay;
    cx-=ax,cy-=ay;
    ex-=dx,ey-=dy;
    fx-=dx,fy-=dy;
    if(make_pair(pii{bx,by},pii{cx,cy})!=make_pair(pii{ex,ey},pii{fx,fy})) return -1;
    dx-=ax,dy-=ay;
    if((dx*by-dy*bx)%(cx*by-cy*bx)) return -1;
    __int128 u,v=(dx*by-dy*bx)/(cx*by-cy*bx);
    if(bx)
    {
        if((dx-cx*v)%bx) return -1;
        u=(dx-cx*v)/bx;
    }
    else
    {
        if((dy-cy*v)%by) return -1;
        u=(dy-cy*v)/by;
    }
    return ((u-v)%3+3)%3;
}

void Solve()
{
    ll ax,ay,bx,by,cx,cy,dx,dy,ex,ey,fx,fy;
    cin >> ax >> ay >> bx >> by >> cx >> cy >> dx >> dy >> ex >> ey >> fx >> fy;
    if(calc(ax,ay,bx,by,cx,cy,dx,dy,ex,ey,fx,fy)==0)
    {
        cout << "Yes\n";
        return;
    }
    if(calc(ax,ay,bx,by,cx,cy,ex,ey,fx,fy,dx,dy)==1)
    {
        cout << "Yes\n";
        return;
    }
    if(calc(ax,ay,bx,by,cx,cy,fx,fy,dx,dy,ex,ey)==2)
    {
        cout << "Yes\n";
        return;
    }
    dx=ex+fx-dx,dy=ey+fy-dy;
    if(calc(ax,ay,bx,by,cx,cy,dx,dy,ex,ey,fx,fy)==0)
    {
        cout << "Yes\n";
        return;
    }
    if(calc(ax,ay,bx,by,cx,cy,ex,ey,fx,fy,dx,dy)==1)
    {
        cout << "Yes\n";
        return;
    }
    if(calc(ax,ay,bx,by,cx,cy,fx,fy,dx,dy,ex,ey)==2)
    {
        cout << "Yes\n";
        return;
    }
    cout << "No\n";
}

int main()
{
    // int t=clock();
    // freopen("gdx.in","r",stdin);
    // freopen("gdx.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while(T--)
    Solve();
    // cerr << clock()-t << '\n';
    return 0;
}