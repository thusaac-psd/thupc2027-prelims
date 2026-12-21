#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#define fop(name) freopen(name".in","r",stdin),freopen(name".out","w",stdout)
typedef unsigned long long ull;
typedef long long ll;
const ull N=2000010;
ull T,n;
ll a[N];
std::vector<ull> tr[N];
ll x[N],y[N],z[N];
void dfs(ull u,ull fa)
{
	x[u]=y[u]=std::max(0ll,-a[u]);
	z[u]=a[u];
	for(ull v:tr[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		ll p1,p2;
		ll tmp=a[v]-a[u];
		// {y,y+tmp}
		p1=x[v],p2=x[v]+tmp;
		if(p1>p2) std::swap(p1,p2);
		p2+=y[v]-x[v];
		z[u]+=z[v]-a[v];
		if(p2>x[u]) x[u]=p2;
		if(x[u]>y[u]) std::swap(x[u],y[u]);
		if(p1>x[u]) x[u]=p1;
		if(x[u]>y[u]) std::swap(x[u],y[u]);
	}
}
int main()
{
	scanf("%llu",&T);
	while(T--)
	{
		scanf("%llu",&n);
		for(ull i(1);i<=n;++i) tr[i].resize(0);
		for(ull i(1);i<=n;++i) scanf("%lld",&a[i]);
		for(ull i(1),u,v;i<n;++i)
			scanf("%llu%llu",&u,&v),tr[u].push_back(v),tr[v].push_back(u);
		dfs(1,0);
		printf("%lld\n",x[1]+y[1]+z[1]);
	}
	return 0;
}
/*
let ci timed add

ci+ai times minus
sum ai + 2sum ci - sum min{cu,cv}+min{cu+au,cv+av}

ci>=max{0,-ai}

fux: when it is cu=x, made all subu ctr

at first fux=2x

each time f'ux = fux+min{fvy-min{x,y}-min{x+au,y+av}}

we can know fux+2>=fu(x+1)

fux-2x>=fu(x+1)-2(x+1)

what good property!

when y up, fvy-y-(y+av)=fvy-2y-av down

case 1. eq, then never used
case 2. less 1, then only make 1-right add 1
case 3. less 2 or more, then all use y+1

so it always can be described as 2-1-0

?

nonono

wrongwrongwrong

guess ddfux >=0

leaf ok

if ddfvy >=0, won't any bad

then ddfux >=0 !!!

actually only care first min-pos, and all dif after it

it is described like: (x,y,z) that
- f(i+1)-fi > 0 first is x
- f(i+1)-fi = 2 first is y
- fuy = 2y+z
- fux = x+y+z

*/