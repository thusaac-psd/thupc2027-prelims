#include<bits/stdc++.h>
using namespace std;
template <typename T>inline void read(T &x)
{
    x=0;char c=getchar();bool f=0;
    for(;c<'0'||c>'9';c=getchar())f|=(c=='-');
    for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c-'0');
    x=(f?-x:x);
}
const int N = 5e5+7;
int n,m;
int s,L;
vector<int> ed;
vector<int> G[N][2];
int vis[N][2];
void get(int c)
{
	queue<int> q;
	if(c==0)
	{
		vis[s][c]=1;
		q.push(s);
	}
	else 
	{
		for(int x:ed)
		vis[x][c]=1,q.push(x);
	}
	while(!q.empty())
	{
		int x=q.front();
		q.pop();
		for(int y:G[x][c])
		{
			if(!vis[y][c])
			{
				vis[y][c]=1;
				q.push(y);
			}
		}
	}
}
int U[N],V[N],W[N],fa[N];
int gf(int x)
{
	if(x==fa[x])return x;
	return fa[x]=gf(fa[x]);
}
bool mg(int x,int y)
{
	if(gf(x)==gf(y))return 0;
	fa[gf(x)]=gf(y);
	return 1;
}
int p[N];
bool cmp(int x,int y)
{
	return W[x]>W[y];
}
int main()
{
	read(n);read(m);
	for(int i=1;i<=m;i++)
	{
		read(U[i]);read(V[i]);read(W[i]);
		G[U[i]][0].push_back(V[i]);
		G[V[i]][1].push_back(U[i]);
	}
	read(s);read(L);
	for(int i=1;i<=L;i++)
	{
		int x;
		read(x);
		ed.push_back(x);
	}
	get(0);get(1);
	int t=n+1;
	for(int i=1;i<=n+1;i++)fa[i]=i;
	for(int x:ed)mg(x,t);
	for(int i=1;i<=m;i++)p[i]=i;
	sort(p+1,p+m+1,cmp);
	long long ans=0;
	for(int o=1;o<=m;o++)
	{
		int i=p[o];
		if(!vis[U[i]][0]||!vis[V[i]][1])continue;
		ans+=W[i];
		if(mg(U[i],V[i]))ans-=W[i];
	}
	cout<<ans;
    return 0;
}
