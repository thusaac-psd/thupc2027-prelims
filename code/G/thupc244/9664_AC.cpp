#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace IO
{
	char buf[1<<16],*p1=buf,*p2=buf,ibuf;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,sizeof(buf),stdin)),p1==p2?EOF:*p1++)
	int rd(int x=0,int f=1)
	{
		for(;!isdigit(ibuf);ibuf=getchar())if(ibuf=='-')f=-1;
		for(;isdigit(ibuf);ibuf=getchar())x=x*10+(ibuf^48);
			return x*f;
	}
	int rds(char* s,int n=0)
	{
		for(;!isgraph(ibuf);ibuf=getchar())if(ibuf==EOF)return -1;
		for(;isgraph(ibuf);ibuf=getchar())s[n++]=ibuf;
			return s[n]=0,n;
	}
}using IO::rd;using IO::rds;
#define pii pair<int,int>
#define a first
#define b second
int a[300030],b[300030],c[300030];
vector<int>v[300030],w[300030];
bool vis1[300030],vis2[300030];
void dfs1(int x)
{
	if(vis1[x])return;
	vis1[x]=1;
	for(int y:v[x])dfs1(y);
}
void dfs2(int x)
{
	if(vis2[x])return;
	vis2[x]=1;
	for(int y:w[x])dfs2(y);
}
int pa[300030];
int find(int x)
{
	return pa[x]==x?x:pa[x]=find(pa[x]);
}
void con(int x,int y)
{
	pa[find(x)]=find(y);
}
signed main()
{
	ios::sync_with_stdio(false);
	cout.tie(0);
	int T=1;
//	T=rd();
	while(T--)
	{
		int n=rd(),m=rd();
		for(int i=1;i<=n;i++)pa[i]=i;
		for(int i=0;i<m;i++)a[i]=rd(),b[i]=rd(),c[i]=rd(),v[a[i]].push_back(b[i]),w[b[i]].push_back(a[i]);
		int S=rd();dfs1(S);
		int l=rd();vector<int>T;for(int i=0;i<l;i++)
		{
			int x=rd();
			dfs2(x);
			T.push_back(x);
		}
		for(int i=1;i<l;i++)con(T[i-1],T[i]);
		vector<int>p(m);for(int i=0;i<m;i++)p[i]=i;
		sort(p.begin(),p.end(),[&](int x,int y){return c[x]>c[y];});
		for(int i=1;i<=n;i++)vis1[i]&=vis2[i];
		int ans=0;
		for(int i:p)if(vis1[a[i]]&&vis1[b[i]])if(find(a[i])!=find(b[i]))con(a[i],b[i]);else ans+=c[i];
		cout<<ans<<'\n';
	}
}
