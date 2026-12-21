#include<bits/stdc++.h>
using namespace std;
int head[2000005],cnt,n;
struct qxx{int to,next;}a[4000005];
void add(int aa,int bb)
{
	a[++cnt].to=bb;
	a[cnt].next=head[aa];
	head[aa]=cnt;
}
int x[2000005];
long long val[2000005][2],res[2000005],ans;
void dfs(int u,int fa)
{
	val[u][0]=val[u][1]=res[u]=0;
	vector<long long>vec[2];
	long long mx0a=0,mx0b=0,mx1a=0,mx1b=0;
	for(int i=head[u];i!=-1;i=a[i].next)
	{
		int v=a[i].to;
		if(v==fa) continue;dfs(v,u);
		if(val[v][1]>mx1a) mx1b=mx1a,mx1a=val[v][1];
		else if(val[v][1]>mx1b) mx1b=val[v][1];
		if(val[v][0]>mx0a) mx0b=mx0a,mx0a=val[v][0];
		else if(val[v][0]>mx0b) mx0b=val[v][0];
	}
	long long aa=max(mx1b,x[u]+mx0b);
	val[u][1]=aa;val[u][0]=aa-x[u];
	for(int i=head[u];i!=-1;i=a[i].next)
	{
		int v=a[i].to;
		if(v==fa) continue;
		// cout<<u<<" "<<v<<":"<<res[v]<<endl;
		if(val[v][1]>aa||val[v][0]>aa-x[u])
		res[v]+=max(val[v][0]-(aa-x[u]),val[v][1]-aa);
		else
		{
			long long tmp=min(aa-val[v][1],aa-x[u]-val[v][1]);
			tmp=min(tmp,res[v]);
			res[v]-=tmp;
		}
		res[u]+=res[v];
	}
	// cout<<u<<":"<<val[u][0]<<" "<<val[u][1]<<" "<<res[u]<<endl;
}
int main()
{
	int tim;cin>>tim;
	while(tim--)
	{
		int aa,bb;cnt=0;scanf("%d",&n);
		for(int i=1;i<=n;i++)
		scanf("%d",&x[i]),head[i]=-1;
		for(int i=1;i<n;i++)
		scanf("%d%d",&aa,&bb),add(aa,bb),add(bb,aa);dfs(1,0);
		printf("%lld\n",val[1][0]+val[1][1]+res[1]);
	}
	return 0;
}