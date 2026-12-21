#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define db double
inline ll read(){
	char ch=getchar(); ll a=0; int fg=0;
	while(ch>'9'||ch<'0') {	if(ch=='-') fg=1;ch=getchar();	}
	while('0'<=ch&&ch<='9') a=(a<<1)+(a<<3)+(ch^48),ch=getchar();
	if(fg) a=-a; return a;
}
#define mod 998244353
#define MAXN 2000010
int n,m;
ll a[MAXN];
vector<int> ver[MAXN];
void add(int u,int v){
	ver[u].push_back(v);
}
ll mx[MAXN],mn[MAXN],f[MAXN];
void dfs(int u,int fa){
	ll mx1=max(a[u],0ll),mx2=max(a[u],0ll);
	for(int v:ver[u]){
		if(v==fa) continue ;
		dfs(v,u);
		ll k=f[v]+max(mn[v],a[u]-mx[v]);
		if(mx1<k) mx2=mx1,mx1=k;
		else if(mx2<k) mx2=k;
		k=min(mx[v],a[u]-mn[v]);
		if(mx1<k) mx2=mx1,mx1=k;
		else if(mx2<k) mx2=k;
	}
	f[u]=mx1+mx2-a[u];
	mx[u]=mx2;
	mn[u]=a[u]-mx2;
}
void init(){
	for(int i=1;i<=n;i++) ver[i].clear();
}
void MAIN(){
	mx[0]=-1,mn[0]=1;
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v),add(v,u);
	}
	dfs(1,0);
	printf("%lld\n",f[1]);
	init();
}
signed main(){
	//#ifdef freopen_flag
//	freopen("test.in","r",stdin);
	//#endif
	int _T=1;
	_T=read();
	while(_T--) MAIN();
	return 0;
}