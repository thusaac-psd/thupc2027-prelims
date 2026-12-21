#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef long long ll;
inline ll read(){
	ll n=0, f=1;
	char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
	while(c<='9'&&c>='0') n=(n<<1)+(n<<3)+c-'0',c=getchar();
	return n*f;
}
const int N=2e6+5;
int n;
int a[N];
vector<int> g[N];
vector<ll> c[N]; ll f[N],s[N];
void dfs(int u,int fa){
	c[u].clear();
	ll st=max(a[u],0ll);
	f[u]=2*st,s[u]=-2;
	c[u].push_back(st),c[u].push_back(st),c[u].push_back(st),c[u].push_back(st);
		// printf("%d:\n",(signed)u);
		// printf("f(%lld) = %lld, sl(%lld) = %lld\n",st,f[u],st,s[u]);
		// printf("c:  ");
		// for(auto p:c[u]) printf("%lld,",p);
		// puts("");
	for(auto v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		f[u]+=f[v];
		s[u]+=s[v];
		for(auto p:c[v]) c[u].push_back(p);
	}
	sort(c[u].begin(),c[u].end());
		// printf("%d:\n",(signed)u);
		// printf("f(%lld) = %lld, sl(%lld) = %lld\n",st,f[u],st,s[u]);
		// printf("c:  ");
		// for(auto p:c[u]) printf("%lld,",p);
		// puts("");
	if(u!=1){
		f[u]=f[u]-2*st+a[u];
		s[u]-=2;

		// printf("%d:\n",(signed)u);
		// printf("f(%lld) = %lld, sl(%lld) = %lld\n",st,f[u],st,s[u]);
		// printf("c:  ");
		// for(auto p:c[u]) printf("%lld,",p);
		// puts("");
		
		int py=max(0ll,a[fa]-a[u]);
		int d=abs(a[fa]-a[u]);
		st+=py;
		for(auto &p:c[u]) p+=py;
		int pos=st,fp=f[u],j=0;
		while(s[u]<=-2){
			fp+=s[u]*(c[u][j]-pos);
			pos=c[u][j];
			j++,s[u]++;
		}
		assert(s[u]==-1);
		st=max(a[fa],0ll);
		if(d<=pos-st) pos-=d,fp+=d;
		else fp+=(pos-st),pos=st;
		f[u]=fp+2*(pos-st);
		c[u][j-1]=pos,j--,s[u]=-2;
		if(j){
			for(int z=0;z<signed(c[u].size())-j;z++) c[u][z]=c[u][z+j];
			for(int z=1;z<=j;z++) c[u].pop_back();
		}
		while(signed(c[u].size())>2) c[u].pop_back();
	}
		// printf("%d:\n",(signed)u);
		// printf("f(%lld) = %lld, sl(%lld) = %lld\n",st,f[u],st,s[u]);
		// printf("c:  ");
		// for(auto p:c[u]) printf("%lld,",p);
		// puts("");
}
void solve(){
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	ll C=0;
	for(int i=1;i<=n;i++) C+=a[i];
	int st=max(0ll,a[1]);
	ll ans=f[1];
	for(auto p:c[1]){
		f[1]+=(p-st)*s[1];
		s[1]++;
		ans=min(ans,f[1]);
	}
	printf("%lld\n",ans-C);
}
signed main(){
	int T=read();
	while(T--) solve();

	return 0;
}