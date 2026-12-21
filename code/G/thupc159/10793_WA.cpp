#include<bits/stdc++.h>
#define N 1000010
#define int long long
#define mod 1000000007
using namespace std;
inline int read()
{
    int w=1,s=0;char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') w=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        s*=10,s+=ch-'0';
        ch=getchar();
    }
    return w*s;
}
int qpow(int a,int b)
{
	int ret=1;
	for(int i=b;i;i>>=1){
		if(i&1) ret*=a,ret%=mod;
		a*=a,a%=mod;
	}
	return ret;
}
int gcd(int x,int y)
{
	if(!x) return y;
	return gcd(y%x,x);
}
int lowbit(int x)
{
	return x&(-x);
}
typedef pair<int,int> pb;
int n,m,s,l;
struct node{
	int nxt;
	int from;
	int to;
	int w;
}edge[N],edge1[N];
int head[N],head1[N],tot,tot1,q[N];
void add(int u,int v,int w)
{
	edge[++tot].nxt=head[u];
	edge[tot].to=v;
	edge[tot].w=w;
	edge[tot].from=u;
	head[u]=tot;
	edge1[++tot1].nxt=head1[v];
	edge1[tot1].to=u;
	head1[v]=tot1;
}
queue<int> que;
int vis[N],vis1[N],vs[N];
void bfs()
{
	for(int i=1;i<=n;i++) vs[i]=0;que.push(s);vs[s]=1;
	while(que.size()){
		int u=que.front();que.pop();
		for(int i=head[u];i;i=edge[i].nxt){
			int v=edge[i].to;vis[i]=1;
			if(vs[v]) continue;
			vs[v]=1;
			que.push(v);
		}
	}
}
void bfs1()
{
	for(int i=1;i<=n;i++) vs[i]=0;for(int i=1;i<=l;i++) que.push(q[i]),vs[q[i]]=1;
	while(que.size()){
		int u=que.front();que.pop();
		for(int i=head1[u];i;i=edge1[i].nxt){
			int v=edge1[i].to;vis1[i]=1;
			if(vs[v]) continue;
			vs[v]=1;
			que.push(v);
		}
	}
}
int fa[N],p[N],id[N];
int find(int x)
{
	if(fa[x]==x) return x;
	return fa[x]=find(fa[x]);
}
bool cmp(int x,int y)
{
	return edge[x].w>edge[y].w;
}
signed main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		add(u,v,w);
	}
	s=read(),l=read();
	for(int i=1;i<=l;i++) q[i]=read();
	bfs();bfs1();
	for(int i=1;i<=tot;i++) vis[i]+=vis1[i];
	for(int i=1;i<=n;i++) fa[i]=i,id[i]=i;
	for(int i=1;i<=l;i++) p[q[i]]=1;
	sort(id+1,id+tot+1,cmp);int ans=0;
	for(int w=1;w<=tot;w++){
		int i=id[w];
		if(vis[i]<2) continue;ans+=edge[i].w;
		int u=edge[i].from,v=edge[i].to;
		u=find(u),v=find(v);
		if(u==v) continue;
		if(p[u]&&p[v]) continue;
		p[u]|=p[v];fa[v]=u;
		ans-=edge[i].w;
	}
	cout<<ans;
	return 0;
}