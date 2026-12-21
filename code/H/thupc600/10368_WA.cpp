#include<bits/stdc++.h>
namespace LMY{
	template<typename P,typename Q>
	P max(P x,Q y){return x<y?y:x;}
	template<typename P,typename Q>
	P min(P x,Q y){return x>y?y:x;}
	using std::pair;
	#define int long long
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
	int n,a[N],w[N],ans;
	std::vector<int> G[N];
	void dfs(int u,int frm)
	{
		for(int v:G[u]) if(v^frm) dfs(v,u);
		a[u]-=a[frm];
		int mn=0,mx=0;
		for(int v:G[u]) if(v^frm) mn=min(mn,w[v]),mx=max(mx,w[v]);
		int tmp=min(mx,-mn);ans+=tmp;mx-=tmp,mn+=tmp;
		if(!frm)
		{
			int cmn=0,cmx=0,smn=0,smx=0;
			for(int v:G[u])
			{
				if(v^frm)
				{
					if(mn==w[v]) cmn++;
					else smn=min(smn,w[v]);
					if(mx==w[v]) cmx++;
					else smx=max(smx,w[v]);
				}
			}
			if(mn==0&&mx==0) ans+=abs(a[u]);
			else if(mx==0)
			{
				if(a[u]<=mn) ans+=-a[u];
				else
				{
					ans+=a[u]-mn*2;
					if(cmn==1) ans-=min(a[u],smn)-mn;
				}
			}
			else
			{
				if(a[u]>=mx) ans+=a[u];
				else
				{
					ans+=mx*2-a[u];
					if(cmx==1) ans-=mx-max(smx,a[u]);
				}
			}
			return ;
		}
		if(mn==0&&mx==0) w[u]=-a[u];
		else if(mx==0)
		{
			if(a[u]>=0) w[u]=-a[u]+mn;
			else
			{
				tmp=min(-a[u],-mn);mn+=tmp;
				w[u]=-a[u]-tmp+mn;ans+=tmp;
			}
		}
		else
		{
			if(a[u]<=0) w[u]=-a[u]+mx;
			else
			{
				tmp=min(a[u],mx);mx-=tmp;
				w[u]=-a[u]+tmp+mx;ans+=tmp;
			}
		}
		a[u]+=a[frm]; 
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

//1 4
//1 -1 1 -1
//1 2
//2 3
//3 4
//
//1 -2 2 -2






