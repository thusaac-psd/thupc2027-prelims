#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+5;
char _buf[1<<26],*IS=_buf;
#define getchar() (*IS++)
int rd()
{
	char ch=getchar();while((ch<'0' || ch>'9') && ch!='-')ch=getchar();
	int res=0;bool fl=0;if(ch=='-')fl=1,ch=getchar();
	while(ch>='0' && ch<='9')res=(res<<1)+(res<<3)+(ch&15),ch=getchar();
	return (fl?-res:res);
}
int T,n,fa[N];
ll a[N],a0[N],a1[N];
vector<int>son[N];
ll f[N],g[N],all[N];
void dfs1(int x,int prt)
{
	f[x]=g[x]=all[x]=0;
	ll mx0=0,mx1=0;
	for(auto y:son[x])if(y!=prt)
	{
		dfs1(y,x),fa[y]=x;
		mx0=max(mx0,a0[y]+f[y]);
		mx1=max(mx1,a1[y]+f[y]);
	}
	if(mx1<mx0+a[x])mx1=mx0+a[x];
	else mx0=mx1-a[x];
	f[x]=mx0-a0[x];
}
void dfs2(int x,int prt)
{
	if(x!=1)
	{
		ll mx0=0,mx1=0;
		for(auto y:son[x])if(y!=prt)
		{
			mx0=max(mx0,a0[y]+f[y]);
			mx1=max(mx1,a1[y]+f[y]);
		}
		mx0=max(mx0,a0[prt]+g[x]);
		mx1=max(mx1,a1[prt]+g[x]);
		if(mx1<mx0+a[x])mx1=mx0+a[x];
		else mx0=mx1-a[x];
		all[x]=mx0-a0[x];
	}
	else all[x]=f[x];
	pair<ll,int>mx00={0,0},mx01={0,0},mx10={0,0},mx11={0,0};
	if(x!=1)mx00={a0[prt]+g[x],0},mx10={a1[prt]+g[x],0};
	for(auto y:son[x])if(y!=prt)
	{
		pair<ll,int>now0={a0[y]+f[y],y},now1={a1[y]+f[y],y};
		if(now0>mx00)mx01=mx00,mx00=now0;
		else if(now0>mx01)mx01=now0;
		if(now1>mx10)mx11=mx10,mx10=now1;
		else if(now1>mx11)mx11=now1;
	}
	for(auto y:son[x])if(y!=prt)
	{
		ll mx0=0,mx1=0;
		if(mx00.second==y)mx0=mx01.first;else mx0=mx00.first;
		if(mx10.second==y)mx1=mx11.first;else mx1=mx10.first;
		if(mx1<mx0+a[x])mx1=mx0+a[x];
		else mx0=mx1-a[x];
		g[y]=mx0-a0[x];
		dfs2(y,x);
	}
}
void solve()
{
	n=rd();
	for(int i=1;i<=n;i++)a[i]=rd(),a0[i]=(a[i]<0?-a[i]:0),a1[i]=(a[i]>0?a[i]:0),son[i].clear();
	for(int i=1,x,y;i<n;i++)x=rd(),y=rd(),son[x].push_back(y),son[y].push_back(x);
	dfs1(1,0),dfs2(1,0);
	ll ans=4e18;
	// for(int i=1;i<=n;i++)cout<<f[i]<<" ";cout<<endl;
	// for(int i=1;i<=n;i++)cout<<g[i]<<" ";cout<<endl;
	// for(int i=1;i<=n;i++)cout<<all[i]<<" ";cout<<endl;
	for(int i=1;i<=n;i++)ans=min(ans,all[i]*2+abs(a[i]));
	for(int i=2;i<=n;i++)
	{
		ll mx0=max(f[i]+a0[i],g[i]+a0[fa[i]]);
		ll mx1=max(f[i]+a1[i],g[i]+a1[fa[i]]);
		ans=min(ans,mx0+mx1);
	}
	printf("%lld\n",ans);
}
int main()
{
	// freopen(".in","r",stdin);
	fread(_buf,1,1<<26,stdin);
	T=rd();
	while(T--)solve();
	return 0;
}