#include <bits/stdc++.h>
using namespace std;
typedef __int128 ll;

#define pt vec

struct vec
{
    ll x,y;

    void mul(ll t) {x *= t,y *= t;}
    void read() {int tx,ty;scanf("%d %d",&tx,&ty);x = tx,y = ty;}
	pt add(pt z) { return {x + z.x, y + z.y}; }
	pt min(pt z) { return {x - z.x, y - z.y}; }
};

ll xabs(ll x) {return x >= 0?x:-x;}

ll dis(vec a,vec b) {return xabs(a.x - b.x) + xabs(a.y - b.y);}
ll xdis(vec a,vec b) {return xabs(xabs(a.x - b.x) - xabs(a.y - b.y));}

typedef valarray <ll> vt;

pair <bool,vec> make(vec a,vec b,vec c)
{
    // printf("make {%lld,%lld} {%lld,%lld} {%lld,%lld}\n",a.x,a.y,b.x,b.y,c.x,c.y);
    // x b.x + y c.x = a.x
    // x b.y + y c.y = a.y
    ll g = __gcd(b.x,b.y);
    vt x = {b.x,c.x,a.x},y = {b.y,c.y,a.y};
    x *= b.y,y *= b.x;
    assert(x[0] == y[0]);
    y -= x;
    // printf("{%lld,%lld,%lld}\n",y[0],y[1],y[2]);
    if(y[1] == 0 || y[2] % y[1]) 
        return make_pair(false,vec{});
    // printf("xx\n");
    vec ans = {0,y[2] / y[1]};
    // assert(abs(ans.y) <= 4e9); 
    if(b.x != 0)
    {
        if((a.x - ans.y * c.x) % b.x) return make_pair(false,vec{});
        ans.x = (a.x - ans.y * c.x) / b.x;
        assert(ans.x * b.x + ans.y * c.x == a.x && 
            ans.x * b.y + ans.y * c.y == a.y);
        return make_pair(true,ans);
    }
    if(b.y == 0) return make_pair(false,vec{});
    if((a.y - ans.y * c.y) % b.y) return make_pair(false,vec{});
    ans.x = (a.y - ans.y * c.y) / b.y;
        assert(ans.x * b.x + ans.y * c.x == a.x && 
            ans.x * b.y + ans.y * c.y == a.y);
    return make_pair(true,ans);
}

void solve()
{
    vec p[3],q[3];
    p[0].read(),p[1].read(),p[2].read();
    q[0].read(),q[1].read(),q[2].read();
    p[1] = p[1].min(p[0]),p[2] = p[2].min(p[0]);
    for(int i = 0;i < 3;i++) q[i] = q[i].min(p[0]);
    p[0] = {0,0};
    vec vp[3] = {},vq[3] = {};
    for(int i = 0;i < 3;i++)
    {
        auto tmp = make(p[i],p[1],p[2]);
        assert(tmp.first);
        vp[i] = tmp.second;
        // printf("p[%d] = {%lld,%lld}\n",i,vp[i].x,vp[i].y);
    }
    
    for(int i = 0;i < 3;i++)
    {
        auto tmp = make(q[i],p[1],p[2]);
        if(!tmp.first) return printf("No\n"),void();
        vq[i] = tmp.second;
    }
    
    for(int i = 0;i < 3;i++)
        if(((vq[i].x - vq[i].y) % 3 + 3) % 3 != ((vp[i].x - vp[i].y) % 3 + 3) % 3)
            return printf("No\n"),void();
    
    int cnt = 0;
    for(int i = 0;i < 3;i++) for(int j = i + 1;j < 3;j++)
    {
        if(dis(vq[i],vq[j]) == 1)
            cnt++;
        if(dis(vq[i],vq[j]) == 0 || (dis(vq[i],vq[j]) == 2 && xdis(vq[i],vq[j])))
            return printf("No\n"),void();
    }
    if(cnt != 2) return printf("No\n"),void();
    printf("Yes\n"),void();
}

int main()
{
    int T;
    scanf("%d",&T);
    while(T--)
        solve();
    return 0;
}