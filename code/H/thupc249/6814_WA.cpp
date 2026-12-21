#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=2e6+10;
LL n,a[N],ans;
basic_string<int> e[N];
struct PII { LL a,b; }f[N];
LL bin[N*2],tot;
void dfs(LL u,LL fa)
{
    PII &x=f[u]; //+ -
    x={0,0};
    if(a[u]>0) x.b=a[u];
    else x.a=-a[u];
    LL mx1=0,mx2=0;
    for(auto v:e[u]) if(v!=fa) dfs(v,u);
    
    LL tot=0;
    for(auto v:e[u])
    {
        if(v==fa) continue;
        PII &y=f[v];
        ans-=min(x.a,y.a);
        ans-=min(x.b,y.b);
        y.a-=min(x.a,y.a);
        y.b-=min(x.b,y.b);
        mx1=max(mx1,y.a);
        mx2=max(mx2,y.b);
        bin[++tot]=y.a;
        bin[++tot]=y.b;
    }
    bin[0]=0;
    sort(bin+1,bin+tot+1);
    LL op=-1,val=1e18;
    LL sum=0;
	for(LL i=0;i<=tot;i++)
    {
    	LL zxz=bin[i];
        sum+=bin[i];
        LL cost=zxz*2-sum-(tot-i)*zxz;
        if(val>=cost) val=cost,op=zxz;
    }
    ans+=val;
    ans+=x.a+x.b;
    x.a+=op;
    x.b+=op;
}
void solve()
{
    for(int i=1;i<=n;i++) e[i].clear();
    scanf("%lld",&n);
    for(int i=1;i<=n;i++) scanf("%lld",a+i);
    for(int i=1;i<n;i++)
    {
        int u,v; scanf("%d%d",&u,&v);
        e[u]+=v,e[v]+=u;
    }
    ans=0;
    dfs(1,0);
    printf("%lld\n",ans);
}
int main()
{
    LL T; scanf("%lld",&T);
    while(T--) solve();
    return 0;
}