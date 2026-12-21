#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
const int maxn=2e6+10;
const int inf=3e18;
inline int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0' || ch>'9')
	{
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0' && ch<='9')x=x*10+ch-'0',ch=getchar();
	return x*f;
}
int tc,n,a[maxn],x,y,F[maxn],dfn[maxn],org[maxn],DFN,hav[maxn],ned[maxn],sn[maxn],M;
vector<int> v[maxn];
inline void dfs1(int x,int fa)
{
	dfn[x]=++DFN,org[DFN]=x;F[x]=fa;
	for(auto y:v[x])if(y!=fa)dfs1(y,x);
}
int A[maxn],B[maxn],c1[maxn],D[maxn],mxd[maxn];//used 1
int pd[maxn],d[maxn];
pii seq[maxn<<1];
signed main()
{
	tc=read();
	while(tc--)
	{
		n=read();for(int i=1;i<=n;i++)v[i].clear(),F[i]=0;
		DFN=0;
		for(int i=1;i<=n;i++)a[i]=read();
		for(int i=1;i<n;i++)x=read(),y=read(),v[x].push_back(y),v[y].push_back(x);
		dfs1(1,0);A[0]=B[0]=0;
		for(int i=n;i>=1;i--)
		{
			int x=org[i];
			a[x]-=a[F[x]];
		}
		//for(int i=1;i<=n;i++)printf("a %lld:%lld\n",i,a[i]);
		int ans=0;
		fill(sn,sn+n+1,0);fill(mxd,mxd+n+1,0);
		for(int i=1;i<=n;i++)
		{
			mxd[i]=0;
			int x=org[i];A[x]=A[F[x]],B[x]=B[F[x]];
			hav[x]=abs(a[x]);
			if(a[x]>=0)
			{
				int used=min(A[x],a[x]);
				A[x]-=used,a[x]-=used;
				ned[x]=a[x];B[x]+=ned[x];
				ans+=ned[x];
			}
			else
			{
				a[x]=-a[x];
				int used=min(B[x],a[x]);
				B[x]-=used,a[x]-=used;
				ned[x]=a[x];A[x]+=ned[x];
				ans+=ned[x];
			}
			//printf("x %lld,ned %lld,hav %lld\n",x,ned[x],hav[x]);
			sn[x]=sn[F[x]]+ned[x];
		}
		//printf("pans1 %lld\n",ans);
		ans=0;
		for(int i=n;i>=1;i--)
		{
			int x=org[i];mxd[x]=max(mxd[x],sn[x]);
			if(F[x])mxd[F[x]]=max(mxd[F[x]],mxd[x]);
		}
		fill(D,D+n+1,0);
		for(int i=1;i<=n;i++)
		{
			int x=org[i];D[x]=D[F[x]];
			int add=min(mxd[x]-D[x],hav[x]);add=max(add,0ll);
			//printf("x %lld,add %lld\n",x,add);
			D[x]+=add;assert(D[x]>=sn[x]);
			d[x]=add;pd[x]=pd[F[x]]+d[F[x]];//2x-\sum \min(x-pd[i],d[i])
			ans+=add;
		}
		//printf("pans2 %lld\n",ans);
		if(n!=1)
		{
			M=0;
			for(int i=1;i<=n;i++)seq[++M]=make_pair(pd[i],-1),seq[++M]=make_pair(pd[i]+d[i],1);
			sort(seq+1,seq+M+1);int dt=2,ss=0,mi=0;
			for(int i=1;i<=M;i++)
			{
				mi=min(mi,ss);dt+=seq[i].se;
				if(i<M)ss+=(seq[i+1].fi-seq[i].fi)*dt; 
			}
			ans+=mi;
		}
		printf("%lld\n",ans);
	} 
	return 0;
}