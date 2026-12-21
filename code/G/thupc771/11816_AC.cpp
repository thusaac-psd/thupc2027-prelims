#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e5+5;
int n,m,num,v[N],s;
bool vis[N];
vector<pair<int,int> >son[N],son1[N];
int prt[N];
int gf(int x){if(x==prt[x])return x;return prt[x]=gf(prt[x]);}
void merge(int x,int y){x=gf(x),y=gf(y);if(x!=y)prt[x]=y;}
int v1[N],rd[N];
int main()
{
	// freopen(".in","r",stdin);
	scanf("%d %d",&n,&m);
	for(int i=1,x,y,z;i<=m;i++)scanf("%d %d %d",&x,&y,&z),son[x].push_back({y,z}),son1[y].push_back({x,z});
	scanf("%d %d",&s,&num);
	for(int i=1;i<=num;i++)scanf("%d",&v[i]);
	for(int i=1;i<=n;i++)prt[i]=i;
	for(int i=2;i<=num;i++)merge(v[i],v[1]);
	queue<int>q;
	q.push(s),v1[s]|=1;
	ll all=0;
	while(!q.empty())
	{
		int x=q.front();q.pop();
		for(auto y:son[x])
		{
			if(v1[y.first]&1^1)q.push(y.first),v1[y.first]|=1;
		}
	}
	for(int i=1;i<=num;i++)q.push(v[i]),v1[v[i]]|=2;
	while(!q.empty())
	{
		int x=q.front();q.pop();
		for(auto y:son1[x])
		{
			if(v1[y.first]&2^2)q.push(y.first),v1[y.first]|=2;
		}
	}
	vector<array<int,3> >eg;
	for(int i=1;i<=n;i++)for(auto j:son[i])if(v1[i]==3 && v1[j.first]==3)
	{
		eg.push_back({j.second,i,j.first});
		all+=j.second;
	}
	// cout<<all<<endl;
	// for(int i=1;i<=n;i++)if(v1[i]==3)cout<<i<<endl;
	sort(eg.begin(),eg.end()),reverse(eg.begin(),eg.end());
	for(auto i:eg)
	{
		if(gf(i[1])!=gf(i[2]))all-=i[0],merge(i[1],i[2]);
	}
	printf("%lld\n",all);
	return 0;
}