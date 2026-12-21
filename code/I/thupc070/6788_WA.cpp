#include<bits/stdc++.h>
using namespace std;
#define N 100010
#define inf 0x3f3f3f3f
#define pb emplace_back
#define int long long
#define pii pair<int,int>
#define fi first
#define sc second
#define mp make_pair
#define il inline
int T; pii p1,p2,p3,q1,q2,q3,u,v;

il pii f(pii x,pii y){return mp(x.fi-y.fi,x.sc-y.sc);}

il bool chk(){
    if(f(p1,q1)!=f(p2,q2)||f(p2,q2)!=f(p3,q3)) return 0;
    int n=abs(u.fi*v.sc+u.sc*v.fi); pii ff=f(p1,q1); 
    int m1=abs(ff.fi*u.sc+ff.sc*u.fi),m2=abs(ff.fi*v.sc+ff.sc*v.fi);
    return (m1%n==0&&m2%n==0);
}

il bool dfs(int st){
    if(chk()) return 1; if(st==5) return 0;

    p1.fi=p2.fi+p3.fi-p1.fi,p1.sc=p2.sc+p3.sc-p1.sc;
    if(dfs(st+1)) return 1;
    p1.fi=p2.fi+p3.fi-p1.fi,p1.sc=p2.sc+p3.sc-p1.sc;

    p2.fi=p1.fi+p3.fi-p2.fi,p2.sc=p1.sc+p3.sc-p2.sc;
    if(dfs(st+1)) return 1;
    p2.fi=p1.fi+p3.fi-p2.fi,p2.sc=p1.sc+p3.sc-p2.sc;

    p3.fi=p1.fi+p2.fi-p3.fi,p3.sc=p1.sc+p2.sc-p3.sc;
    if(dfs(st+1)) return 1;
    p3.fi=p1.fi+p2.fi-p3.fi,p3.sc=p1.sc+p2.sc-p3.sc;

    return 0;
}

il void solve(){
    scanf("%lld%lld%lld%lld%lld%lld",&p1.fi,&p1.sc,&p2.fi,&p2.sc,&p3.fi,&p3.sc);
    scanf("%lld%lld%lld%lld%lld%lld",&q1.fi,&q1.sc,&q2.fi,&q2.sc,&q3.fi,&q3.sc);
    u.fi=p1.fi-p2.fi,u.sc=p1.sc-p2.sc;
    v.fi=p3.fi-p2.fi,v.sc=p3.sc-p2.sc;
    u.fi*=3,u.sc*=3,v.fi*=3,v.sc*=3;
    if(dfs(0)) puts("Yes"); else puts("No");
    return ;
}

signed main(){
    // freopen("a.in","r",stdin);
    // freopen("a.out","w",stdout);
    scanf("%lld",&T); while(T--) solve();
    return 0;
}