#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
inline void read(auto &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
inline void write(auto a){
	if(a<0) putchar('-'),a=-a;
	if(a>9) write(a/10);
	putchar(a%10^48);
}
inline void write(auto a,char c){
	write(a);putchar(c);
}
namespace SHEEP{
	const int N=2e6+5;
	int n;ll a[N],b[N],c[N];
	vector<int> e[N];
	ll dfs(int u,int fa){
		ll mx1=0,mx2=0;ll ans=0,sum=0;
		for(auto v:e[u]) if(v!=fa){
			ans+=dfs(v,u);
			ll pp=max(0ll,max(a[u]-a[v],b[u]-b[v]));
			pp=min(pp,c[v]);a[v]+=pp;b[v]+=pp;ans+=pp;c[v]-=pp;
			ans-=min(a[u],a[v]);ans-=min(b[u],b[v]);
			if(a[v]-a[u]>b[v]-b[u]) a[v]+=c[v];
			else b[v]+=c[v];
			if(a[v]>a[u]){
				ll xx=a[v]-a[u];
				sum+=a[v]-a[u];
				if(mx1<xx){mx2=mx1;mx1=xx;}
				else if(mx2<xx) mx2=xx;
			}
			if(b[v]>b[u]){
				ll xx=b[v]-b[u];
				sum+=b[v]-b[u];
				if(mx1<xx){mx2=mx1;mx1=xx;}
				else if(mx2<xx) mx2=xx;
			}
		}
		a[u]+=mx2;b[u]+=mx2;ans+=a[u]+b[u];
		c[u]=mx1-mx2;ans-=(sum-c[u]);
		return ans;
	}
	void solve(){
		read(n);for(int i=1;i<=n;i++) read(a[i]),b[i]=c[i]=0;
		for(int i=1;i<=n;i++) e[i].clear(); 
		for(int i=1,u,v;i<n;i++){
			read(u);read(v);
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		for(int i=1;i<=n;i++) if(a[i]<0){
			b[i]=-a[i];a[i]=0;
		}
//		putchar('!'); 
		write(dfs(1,0),'\n'); 
	}
}
int main(){
//	int _=clock();
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=1;
	read(T);
	while(T--) SHEEP::solve();
//	cerr<<clock()-_<<endl;
	return 0;
}





