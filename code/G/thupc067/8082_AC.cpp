#include<map>
#include<set>
#include<ctime>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<vector>
#include<random>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define I ll
#define her1 20081214
#define IV void
#define cht 998244353
#define ld long double
#define Aestas16 392699
#define ull unsigned long long
#define cp(x,y)memcpy(x,y,sizeof y)
#define mem(x,val)memset(x,val,sizeof x)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
//#define D(i,j,n)for(int i=j;i>=n;i--)
//#define E(i,now)for(int i=first[now];i;i=e[i].nxt)
//#define F(i,j,n)for(int i=j;i<=n;i++)
//#define DL(i,j,n)for(register ll i=j;i>=n;i--)
//#define EL(i,now)for(register ll i=first[now];i;i=e[i].nxt)
//#define FL(i,j,n)for(register ll i=j;i<=n;i++)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = long long;
const int maxn = 1e6+5;bool vis[2][maxn];
i64 n,m,s,l,q[maxn],fa[maxn];vector<i64>G[2][maxn];
struct edge{
	i64 u,v,w;
	bool operator<(const edge&V)const{
		return w>V.w;
	}
}e[maxn];
i64 find(i64 x){return fa[x]==x?x:fa[x]=find(fa[x]);}
IV BFS(i64 t,vector<i64>a){
	queue<i64>q;
	for(i64 x:a)q.push(x),vis[t][x]=1;
	while(!q.empty()){
		i64 u=q.front();q.pop();
		for(i64 v:G[t][u])if(!vis[t][v])
			vis[t][v]=1,q.push(v);
	}
}

int main(){
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);

	n=read();m=read();
	F(i,1,n)fa[i]=i;
	F(i,1,m){
		auto&[u,v,w]=e[i];
		u=read(),v=read(),w=read();
		G[0][u].push_back(v);
		G[1][v].push_back(u);
	}
	s=read();l=read();
	F(i,1,l)q[i]=read(),fa[q[i]]=q[1];
	BFS(0,{s});
	BFS(1,vector<i64>(q+1,q+1+l));
	sort(e+1,e+1+m);
	i64 ans=0;
	F(i,1,m){
		auto[u,v,w]=e[i];
		// cout<<vis[0][u]<<' '<<vis[1][v]<<endl;
		if(!vis[0][u]||!vis[1][v])continue;
		u=find(u);v=find(v);
		if(u==v)ans+=w;else fa[u]=v;
	}
	cout<<ans;
	return 0;
}