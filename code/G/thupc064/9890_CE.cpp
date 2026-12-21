#include <iostream>
using namespace std;

int main() {
    // Your code here
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

#define debug(args...) fprintf(stderr, args)

typedef long long ll;

#define REP(i, l, r) for(int i = (l), i##_end = (r); i <= i##_end; ++i)
#define FOR(i, l, r) for(int i = (l), i##_end = (r); i <  i##_end; ++i)
#define PER(i, l, r) for(int i = (l), i##_end = (r); i >= i##_end; --i)
#define DFR(i, l, r) for(int i = (l), i##_end = (r); i >  i##_end; --i)
 
template<class T>T Min(const T &a, const T &b) {return a < b ? a : b;}
template<class T>T Max(const T &a, const T &b) {return a > b ? a : b;}
template<class T>bool Chkmin(T &a, const T &b) {return a > b ? a = b, 1 : 0;}
template<class T>bool Chkmax(T &a, const T &b) {return a < b ? a = b, 1 : 0;}

const int N = 3e5 + 5;
int fa[N]; 
vector<int>e1[N],e2[N];
int a[N];
bool vis1[N];
bool vis2[N];
int q[N];
	vector<tuple<int,int,int> > edges;int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);
	}
int main() {
//#ifdef Ace
//	freopen("a.in", "r", stdin);
//#endif
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int n,m;cin>>n>>m;
	for(int i=1;i<=m;++i) {
		int u,v,w;cin>>u>>v>>w;
		e1[u].push_back(v);
		e2[v].push_back(u);
		edges.push_back({u,v,w});
	}
	int s,L;cin>>s>>L;
	for(int i=1;i<=L;++i)cin>>a[i];
	int fr=1,ba=0;
	vis1[q[ba=1]=s]=1;
	while(fr<=ba) {
		int u=q[fr++];
		for(int &v: e1[u])if(!vis1[v]) vis1[q[++ba]=v]=1;
	}
	
	fr=1,ba=0;
	REP(i,1,L) vis2[q[++ba]=a[i]]=1;
	while(fr<=ba) {
		int u=q[fr++];
		for(int &v: e2[u])if(!vis2[v]) vis2[q[++ba]=v]=1;
	}
	
	REP(i,1,n)fa[i]=i;
	ll ans=0;
	vector<tuple<int,int,int> > awa;
	for(auto&[u, v, w]:edges) {
		if(vis1[u] && vis2[v]) {
			awa.push_back({u,v,w});
			ans+=w;
		}
	}
	sort(awa.begin(), awa.end(), [](tuple<int,int,int>x,tuple<int,int,int> y){
		return get<2>(x)>get<2>(y); 
	});
	
	REP(i,1,L)fa[a[i]]=0;
	for(auto&[u,v,w]:awa) {
		u=find(u),v=find(v);if(u!=v)ans-=w,fa[u]=v;
	}
	cout<<ans<<'\n';
	return 0;
} 