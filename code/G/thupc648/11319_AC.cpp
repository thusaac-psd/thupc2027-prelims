#include<bits/stdc++.h>
using namespace std;
int n,m;
const int M=3e5+5;
#define int long long
int X[M],Y[M],W[M],s,l,Q[M];
struct Graph{
	vector<int> E[M];
	bool vis[M];
	queue<int> q;
	inline void addE(int u,int v){
		E[u].push_back(v);
		return;
	}
	inline void push(int u){
		q.push(u);
		vis[u]=1;
		return;
	}
	void bfs(){
		while(!q.empty()){
			int u=q.front();
			q.pop();
			for(auto p:E[u])if(!vis[p]){
				q.push(p);
				vis[p]=1;
			}
		}
		return;
	}
}G,Gr;
vector<array<int,2> > E[M];
int vis[M];
int uvis[M];
int iQ[M],qcnt;
priority_queue<array<int,2> > q;
int id[M];
inline bool cmp(int a,int b){
	return W[a]>W[b];
}
int fa[M],isq[M];
inline int find(int x){
	if(x==fa[x])return x;
	return fa[x]=find(fa[x]);
}
int ans;
inline void merge(int x,int y,int v){
	x=find(x),y=find(y);
	if(x==y)return;
	ans-=v;
	fa[x]=y;
	isq[y]|=isq[x];
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>X[i]>>Y[i]>>W[i];
		G.addE(X[i],Y[i]);
		Gr.addE(Y[i],X[i]);
	}
	cin>>s>>l;
	for(int i=1;i<=l;i++)cin>>Q[i],Gr.push(Q[i]),iQ[Q[i]]=1;
	G.push(s);
	G.bfs(),Gr.bfs();
	for(int i=1;i<=n;i++)if(G.vis[i]&&Gr.vis[i])uvis[i]=1;
	for(int i=1;i<=n;i++)iQ[i]&=uvis[i];
	int icnt=0,pQ=n+1;
	for(int i=1;i<=m;i++)if(uvis[X[i]]&&uvis[Y[i]]){
		ans+=W[i];
		if(iQ[X[i]])X[i]=pQ;
		if(iQ[Y[i]])Y[i]=pQ;
		if(X[i]==Y[i])continue;
		E[X[i]].push_back({Y[i],W[i]});
		E[Y[i]].push_back({X[i],W[i]});
		id[++icnt]=i;
	}
	for(int i=1;i<=n+1;i++){
		fa[i]=i;
		if(iQ[i])isq[i]=1;
	}
	// cout<<ans<<"\n";
	// q.push({0,s});
	// while(!q.empty()){
		// auto P=q.top();q.pop();
		// int val=P[0],u=P[1];
		// // if(iQ[u]&&qcnt>0)continue;
		// if(vis[u])continue;
		// vis[u]=1;
		// // if(iQ[u])qcnt++;
		// ans-=val;
		// for(auto p:E[u])if(!vis[p[0]])q.push({p[1],p[0]});
	// }
	sort(id+1,id+icnt+1,cmp);
	for(int i=1;i<=icnt;i++)if(find(X[id[i]])!=find(Y[id[i]]))merge(X[id[i]],Y[id[i]],W[id[i]]);
	cout<<ans<<'\n';
	return 0;
}