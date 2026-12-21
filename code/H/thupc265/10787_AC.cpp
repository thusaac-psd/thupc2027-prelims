#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define pii pair<int,int>
#define il inline
#define re register
#define fs first
#define sc second
using namespace std;
il int read()
{
	re int x=0;
	re int ff=1;
	re char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')
			ff=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*ff;
}
const int N=2e6+6;
int t,n,a[N],f[N],awa;
vector<pii> e[N];
il void dfs(re int u,re int fa)
{
	f[u]=abs(a[u]);
	for(auto v:e[u])
		if(v.fs^fa){
			dfs(v.fs,u);
			awa=max(awa,f[u]+f[v.fs]+v.sc);
			f[u]=max(f[u],f[v.fs]+v.sc);
		}
	return;
}
signed main()
{
	t=read();
	while(t--){
		n=read();
		for(re int i=1;i<=n;i++)
			a[i]=read();
		if(n==1){
			printf("%lld\n",abs(a[1]));
			continue;
		}
		for(re int i=1;i<n;i++){
			re int u=read(),v=read();
			re int w=abs(a[u]-a[v]);
			e[u].pb({v,w}),e[v].pb({u,w});
		}
		dfs(1,0);
		for(re int i=1;i<=n;i++)f[i]=0;
		for(re int i=1;i<=n;i++)e[i].clear();
		printf("%lld\n",awa/2);awa=0;
	}
	return 0;
}
