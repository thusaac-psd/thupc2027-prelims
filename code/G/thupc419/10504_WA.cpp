#include<bits/stdc++.h>
#define int long long 
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
}
int n,m,s,k,fa[300010];
bool flag[300010],vis1[300010],vis2[300010]; 
vector<int> e[300010],bak[300010],Q;
struct edge{
	int u,v,w;
}E[300010]; 
vector<edge> vec[2];
inline bool cmp(edge &A,edge &B){
	return (A.w>B.w);
}
int que[300010],l,r;
int find(int u){
	if(u!=fa[u]) fa[u]=find(fa[u]);
	return fa[u];
}
void solve(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) fa[i]=i;
	int sum=0;
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		e[u].push_back(v);
		bak[v].push_back(u);
		E[i].u=u,E[i].v=v,E[i].w=w;
		sum+=w;
	}
	s=read(),k=read();
	while(k--) Q.push_back(read());
	que[++r]=s,vis1[s]=1;
	while(l!=r){
		int u=que[++l];
		for(auto v:e[u]){
			if(!vis1[v]){
				vis1[v]=1;
				que[++r]=v;
			}
		}
	}
	l=r=0;
	for(auto x:Q){
		que[++r]=x,vis2[x]=1;
		flag[x]=1;
	}
	while(l!=r){
		int u=que[++l];
		for(auto v:bak[u]){
			if(!vis2[v]){
				vis2[v]=1;
				que[++r]=v;
			}
		}
	}
	for(int i=1;i<=m;i++){
		int u=E[i].u,v=E[i].v;
		if((!vis1[u])||(!vis1[v])||(!vis2[u])||(!vis2[v])){
			sum-=E[i].w;
			continue;
		}
		if((flag[u]||flag[v])&&(!(flag[u]&&flag[v]))) vec[0].push_back(E[i]);
		if((!flag[u])&&(!flag[v])) vec[1].push_back(E[i]); 
	}
	sort(vec[0].begin(),vec[0].end(),cmp);
	sort(vec[1].begin(),vec[1].end(),cmp);
	if(vec[0].size()) sum-=vec[0][0].w;
	for(auto E:vec[1]){
		int u=find(E.u),v=find(E.v);
		if(u==v) continue;
		fa[v]=u; 
		sum-=E.w;
	}
	printf("%lld\n",sum);
	return;
} 
signed main(){
	int T=1;
	while(T--) solve();
	return 0;
}