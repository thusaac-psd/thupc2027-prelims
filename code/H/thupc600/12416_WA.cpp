#include<bits/stdc++.h>
namespace LMY{
	template<typename P,typename Q>
	P max(P x,Q y){return x<y?y:x;}
	template<typename P,typename Q>
	P min(P x,Q y){return x>y?y:x;}
	using std::pair;
	#define int __int128
	#define pii pair<int,int>
	#define ppi pair<pii,int>
	#define pip pair<int,pii>
	#define ppp pair<pii,pii>
	#define lp first
	#define rp second
	#define edl putchar('\n')
	#define lowbit(x) ((x)&(-(x)))
	constexpr int inf=0x3f3f3f3f3f3f3f3f;
	int read()
	{
		int f=1,x=0;char ch=getchar();
		while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
		while('0'<=ch&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar();}
		return x*f;
	}
	void write(int x)
	{
		if(x<0) putchar('-'),x=-x;
		if(x>9) write(x/10);
		putchar(x%10+'0');
	}
	void print(int x,char ed='\n'){write(x);putchar(ed);}
	constexpr int N=2*1e6+100,P=1e9+7;
	int n,a[N],w[N],ans,lim1[N];
	std::vector<int> G[N];
	void dfs(int u,int frm)
	{
		for(int v:G[u]) if(v^frm) dfs(v,u);
		a[u]-=a[frm];int mn=0,mx=0;
		for(int v:G[u]) if(v^frm) mn=min(mn,w[v]),mx=max(mx,w[v]);
		int cmn=0,cmx=0,smn=0,smx=0,cmnl=0,cmxl=0;
		for(int v:G[u])
		{
			if(v^frm)
			{
				if(mn==w[v]) cmn++,cmnl=lim1[v];
				else smn=min(smn,w[v]);
				if(mx==w[v]) cmx++,cmxl=lim1[v];
				else smx=max(smx,w[v]);
			}
		}
		int tmp=min(mx,-mn);ans+=tmp*2;mx-=tmp,mn+=tmp;smx=max(0ll,smx-tmp);smn=min(0ll,smn+tmp);
		if(!frm)
		{
			if(mn==0&&mx==0) ans+=abs(a[u]);
			else if(mx==0)
			{
				if(a[u]<=mn) ans+=-a[u];
				else
				{
					ans+=a[u]-mn*2;
					if(cmn==1) ans-=min(cmnl,min(a[u],smn)-mn);
				}
			}
			else
			{
				if(a[u]>=mx) ans+=a[u];
				else
				{
					ans+=mx*2-a[u];
					if(cmx==1) ans-=min(cmxl,mx-max(smx,a[u]));
				}
			}
			return ;
		}
		if(mn==0&&mx==0) w[u]=-a[u],lim1[u]=abs(a[u]);
		else if(mx==0)
		{
			if(a[u]>=0)
			{
				w[u]=-a[u]+mn;
				if(cmn==1) lim1[u]=a[u]+min(smn-mn,cmnl);
				else lim1[u]=a[u];
			}
			else
			{
				tmp=min(-a[u],-mn);
				mn+=tmp;a[u]+=tmp;
				w[u]=-a[u]+mn;ans+=tmp;
				lim1[u]=-a[u];
				if(cmn==1) lim1[u]+=min(min(0ll,smn+tmp)-mn,cmnl);
			}
		}
		else
		{
			if(a[u]<=0)
			{
				w[u]=-a[u]+mx;
				if(cmx==1) lim1[u]=-a[u]+min(mx-smx,cmxl);
				else lim1[u]=-a[u];
			}
			else
			{
				tmp=min(a[u],mx);
				mx-=tmp;a[u]-=tmp;
				w[u]=-a[u]+mx;ans+=tmp;
				lim1[u]=a[u];
				if(cmx==1) lim1[u]+=min(mx-max(0ll,smx-tmp),cmxl);
			}
		}
	}
	void solve()
	{
		n=read();
		for(int i=1;i<=n;i++) G[i].clear(),a[i]=read();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			G[u].push_back(v);
			G[v].push_back(u);
		}
		ans=0;dfs(1,0);print(ans);
//		std::cout<<"---------------\n";
	}
	signed Main()
	{
		for(int T=read();T--;) solve();
		return 0;
	}
}
signed main()
{
//	system("fc 0.out 0.ans");
//	freopen("0.in","r",stdin);
//	freopen("0.out","w",stdout);
	return LMY::Main();
}


//
//1 -2 2 -2






