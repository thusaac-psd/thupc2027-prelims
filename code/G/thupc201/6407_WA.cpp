#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#define fop(name) freopen(name".in","r",stdin),freopen(name".out","w",stdout)
typedef unsigned long long ull;
typedef long long ll;
const ull N=300010;
ull n,m;
struct edge { ull u,v,w; };
std::vector<edge> es;
std::vector<ull> g[N],ig[N];
std::vector<ull> tmp;
ull st,qsz;
ull vis[N];
void dfs1(ull u)
{
	vis[u]|=1;
	for(ull v:g[u]) if(!(vis[v]&1)) dfs1(v);
}
void dfs2(ull u)
{
	vis[u]|=2;
	for(ull v:ig[u]) if(!(vis[v]&2)) dfs2(v);
}
int main()
{
	scanf("%llu%llu",&n,&m);
	for(ull i(1);i<=m;++i)
	{
		es.emplace_back();
		scanf("%llu%llu%llu",&es.back().u,&es.back().v,&es.back().w);
	}
	scanf("%llu%llu",&st,&qsz);
	while(qsz--)
	{
		ull qi;
		scanf("%llu",&qi);
		es.emplace_back();
		es.back().u=qi; es.back().v=0;
		es.back().w=0x3f3f3f3f3f3f3f3f;
	}
	es.emplace_back();
	es.back().u=0; es.back().v=st;
	es.back().w=0;
	for(edge e:es)
	{
		g[e.u].push_back(e.v);
		ig[e.v].push_back(e.u);
	}
	dfs1(st);
	dfs2(st);
	ull cnt=0;
	for(ull i(1);i<=n;++i) if(vis[i]==3) ++cnt;
	for(edge e:es) if(vis[e.u]==3&&vis[e.v]==3) tmp.push_back(e.w);
	std::nth_element(tmp.begin(),tmp.end()-cnt,tmp.end());
	ull ans=0;
	for(ull i(0);i<tmp.size()-cnt;++i) ans+=tmp[i];
	printf("%llu",ans);
	return 0;
}
/*
add edges with w=inf from each Q to S

now it is that only know S-out and ...?

nonono, wrong

let Q -> T -> S

and w(Q->T)=inf & w(T->S)=0

for m+|Q|+1 var, we have n+1 eqs

sum cin = sum cout

? it nodirection?

oh it have

we can make at most n+1 var unknown

only to know the rank of the matrix

actually it is always n+1?

if sth unconnect, kill
and we know all eq plus is 0

only n, not calc uncon part

but we know ce in N

...

complex

i guess that it not such big

*/