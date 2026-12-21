#include <bits/stdc++.h>
using namespace std;
#define int long long
#define lowbit(x) (x&-x)
#define endl '\n'

namespace satsujinki{
const int maxn=3e5+10;
int n,m,s,l;
int fa[maxn];
bool vis1[maxn],vis2[maxn],flag[maxn];
vector<pair<int,int>>v1[maxn],v2[maxn];
queue<int>q;
struct Edge{
	int u,v,w;
}edge[maxn],edge2[maxn];
int cnt;

bool cmp(Edge _a,Edge _b)
{
	return _a.w>_b.w;
}

inline int find(int id)
{
	return fa[id]==id?id:fa[id]=find(fa[id]);
}

void MAIN()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		fa[i]=i;
	}
	for(int i=1;i<=m;i++)
	{
		cin>>edge[i].u>>edge[i].v>>edge[i].w;
		v1[edge[i].u].emplace_back(edge[i].v,edge[i].w);
		v2[edge[i].v].emplace_back(edge[i].u,edge[i].w);
	}
	cin>>s>>l;
	vis1[s]=true;
	q.emplace(s);
	while(q.size())
	{
		int top=q.front();
		q.pop();
		for(pair<int,int>i:v1[top])
		{
			if(!vis1[i.first])
			{
				q.emplace(i.first);
				vis1[i.first]=true;
			}
		}
	}
	int lst=0;
	while(l--)
	{
		int uu;
		cin>>uu;
		vis2[uu]=true;
		flag[uu]=true;
		q.emplace(uu);
		if(lst)
		{
			fa[uu]=lst;
		}
		else
		{
			lst=uu;
		}
	}
	while(q.size())
	{
		int top=q.front();
		q.pop();
		for(pair<int,int>i:v2[top])
		{
			if(!vis2[i.first])
			{
				q.emplace(i.first);
				vis2[i.first]=true;
			}
		}
	}
	for(int i=1;i<=m;i++)
	{
		if(vis1[edge[i].u]&&vis2[edge[i].v])
		{
			edge2[++cnt]=edge[i];
		}
	}
	sort(edge2+1,edge2+cnt+1,cmp);
	int ans(0);
	for(int i=1;i<=cnt;i++)
	{
		if(!flag[edge2[i].u]&&(find(edge2[i].u)^find(edge2[i].v)))
		{
			fa[find(edge2[i].v)]=find(edge2[i].u);
			flag[edge2[i].u]=true;
		}
		else
		{
			ans+=edge2[i].w;
		}
	}
	cout<<ans<<endl;
}
}

signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	satsujinki::MAIN();
//while(1);
	return 0;
}
/*
time:
memory:
real:


*/