#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define vi vector<int>
#define psb push_back
const int N=3e5+1000,inf=1e18+100;
int n,m;
int U[N],V[N],W[N];
vi e[N],fe[N],E[N],E2[N];
int st,inq[N],deg[N],ed[N];
int bel[N],cnt,vis[N],ok[N];
int dfn[N],low[N],id,stk[N],top,inst[N];
void dfs1(int x){vis[x]=1;
	for(int y:e[x]) if(vis[y]==0) dfs1(y);
}void dfs2(int x){vis[x]=1;
	for(int y:fe[x]) if(vis[y]==0) dfs2(y);
}
void tarjan(int x){
	inst[stk[++top]=x]=1;
	dfn[x]=low[x]=++id;
	for(int y:e[x]){
		if(ok[y]==0) continue;
		if(dfn[y]==0){
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}else if(inst[y]) low[x]=min(low[x],dfn[y]);
	}
	if(low[x]==dfn[x]){
		cnt++;
		while(stk[top]!=x){
			ed[cnt]+=inq[stk[top]];
			inst[stk[top]]=0;
			bel[stk[top--]]=cnt;
		}
		ed[cnt]+=inq[stk[top]];
		inst[stk[top]]=0;
		bel[stk[top--]]=cnt;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>U[i]>>V[i]>>W[i];
		e[U[i]].psb(V[i]);fe[V[i]].psb(U[i]);
	}cin>>st;
	dfs1(st);
	for(int i=1;i<=n;i++) ok[i]=vis[i],vis[i]=0;
	int len;cin>>len;
	for(int i=1;i<=len;i++){
		int x;cin>>x;
		inq[x]=1;
		dfs2(x);
	}for(int i=1;i<=n;i++){ok[i]&=vis[i],vis[i]=0;}
	tarjan(st);
	int ans=0;
	for(int i=1;i<=m;i++){
		if(ok[U[i]]&&ok[V[i]]){
			ans+=W[i];
			if(bel[U[i]]!=bel[V[i]]) E[bel[U[i]]].psb(W[i]);
			else E2[bel[U[i]]].psb(W[i]);
		}
	}
	for(int i=1;i<=cnt;i++){
		if(ed[i]==0){
			int maxx=0;
			for(int y:E[i]){
				maxx=max(maxx,y);
			}ans-=maxx;
		}if(ed[i]<=1&&E2[i].size()==2){
			int maxx=0;
			for(int y:E2[i]){
				maxx=max(maxx,y);
			}ans-=maxx;	
		}
	}cout<<ans;
	return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

2
8
1 1 1 2 2 2 3 6
6
1 1 1 1 2 6
*/