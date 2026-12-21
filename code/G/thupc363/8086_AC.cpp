#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
inline void read(auto &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
inline void write(auto a){
	if(a<0) putchar('-'),a=-a;
	if(a>9) write(a/10);
	putchar(a%10^48);
}
inline void write(auto a,char c){
	write(a);putchar(c);
}
namespace SHEEP{
	const int N=3e5+5;
	int n,m;
	vector<pii> e1[N],e2[N];
	struct edge{
		int u,v,w;
		edge(int u,int v,int w):u(u),v(v),w(w){}
		friend bool operator < (edge a,edge b){
			return a.w>b.w;
		}
	};vector<edge> p;
	queue<int> q;int f1[N],f2[N];
	int f[N];
	int find(int x){
		return f[x]==x?x:f[x]=find(f[x]);
	}
	void solve(){
		read(n);read(m);ll ans=0;
		for(int i=1,u,v,w;i<=m;i++){
			read(u);read(v);read(w);
			e1[u].emplace_back(v,w);
			e2[v].emplace_back(u,w);
		}int s;read(s);q.push(s);f1[s]=1;
		while(!q.empty()){
			int u=q.front();q.pop();
			for(auto v:e1[u]) if(!f1[v.fi]){
				f1[v.fi]=1;q.push(v.fi);
			}
		}int l;read(l);
		for(int i=1,x;i<=l;i++){
			read(x);q.push(x);f2[x]=2;
		}
		while(!q.empty()){
			int u=q.front();q.pop();
			for(auto v:e2[u]) if(!f2[v.fi]){
				f2[v.fi]=1;q.push(v.fi);
			}
		}
		for(int i=1;i<=n;i++) if(f1[i]) for(auto j:e1[i]) if(f2[j.fi]) p.emplace_back(i,j.fi,j.se);
		sort(p.begin(),p.end());for(int i=1;i<=n;i++) if(f2[i]==1) f[i]=i;
		for(auto i:p){
			int u=find(i.u),v=find(i.v);ans+=i.w;
			if(u==v) continue;ans-=i.w;f[u]=v;
		}
		write(ans,'\n');
	}
}
int main(){
//	int _=clock();
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=1;
//	read(T);
	while(T--) SHEEP::solve();
//	cerr<<clock()-_<<endl;
	return 0;
}





