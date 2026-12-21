#include<bits/stdc++.h>
#define N 700005
#define ll long long 

using std::vector;
int n,m;
int l;
int s;
int qn[N];
int fa[N];
using std::pair;
vector<pair<pair<int,int>,int>>W;
vector<pair<int,pair<int,int>>>F;
vector<int>Q;
vector<int>G[N],fG[N];
int T;

inline int get_id(int x){if(qn[x])return T;else return x;}
int vis[N],fvis[N];
inline int find(int x){if(fa[x] == x)return x;else return fa[x] = find(fa[x]);}

int main(){
	scanf("%d%d",&n,&m);
	T = n + 1;
	ll sum = 0;
	for(int i = 1;i <= m;++i){
		int x,y,w;
		scanf("%d%d%d",&x,&y,&w);
		W.emplace_back(pair(x,y),w);
	}
	scanf("%d%d",&s,&l);
	for(int i = 1;i <= l;++i){
		int x;
		scanf("%d",&x);
		Q.push_back(x);
		qn[x] = 1;
	}
	for(auto [p,w] : W){
		auto [x,y] = p;
		G[x].push_back(y);
		fG[y].push_back(x);
	}
	vis[s] = 1,fvis[T] = 1;
	using std::queue;
	queue<int>U;U.push(s);
	while(U.size()){
		auto u = U.front();U.pop();
		for(auto v : G[u]){if(!vis[v]){vis[v] = 1;U.push(v);}}
	}
	for(auto v : Q){U.push(v);fvis[v] = 1;}	
	while(U.size()){
		auto u = U.front();U.pop();
		for(auto v : fG[u]){if(!fvis[v]){fvis[v] = 1;U.push(v);}}
	}
	for(auto [p,w] : W){
		auto [x,y] = p;
		// std::cout<<x<<" "<<y<<" "<<vis[x]<<" "<<fvis[y]<<"\n";
		if(vis[x] && fvis[y]) sum += w,F.emplace_back(-w,pair(get_id(x),get_id(y)));
	}
	for(int i = 1;i <= T;++i)fa[i] = i;
	ll qs = 0;
	std::sort(F.begin(),F.end());
	for(auto [w,p] : F){
		auto [x,y] = p;
		x = find(x),y = find(y);
		if(x != y)fa[x] = y,qs -= w;
	}
	std::cout<<sum - qs<<"\n";
}