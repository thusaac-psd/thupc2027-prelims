#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
//#define int long long
//#define endl '\n'
const int N=2000009;
const int INF=0x3f3f3f3f;
const int mod=998244353;
inline int read(){
	int s=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1; ch=getchar();}
	while(ch>='0'&&ch<='9'){s=(s<<1)+(s<<3)+(ch^48); ch=getchar();}
	return s*=f;
}
inline void write(int x){
	if(x>9)write(x/10);
	putchar(x%10+48);
}
inline void print(int x){
	if(x<0){putchar('-'); x=-x;}
	write(x);
}
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
template<class T> T rnd(T l,T r){return uniform_int_distribution<T>(l,r)(rng);}
inline void file(){
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
}
int n,a[N];
vector<int> g[N];
ll f[N],p[N],m[N];
inline void dfs(int u,int fa){
	f[u]=0;
	vector<ll> vp,vm;
	for(int v:g[u]){
		if(v==fa)continue;
		dfs(v,u);
		f[u]+=f[v];
		vp.push_back(p[v]);
		vm.push_back(m[v]);
	}
	sort(vp.begin(),vp.end()); reverse(vp.begin(),vp.end());
	sort(vm.begin(),vm.end()); reverse(vm.begin(),vm.end());
	if(vp.size()==0){
		vp.push_back(0);
		vm.push_back(0);
	}
	if(vp.size()==1){
		vp.push_back(0);
		vm.push_back(0);
	}
	//+vp[1],-vm[1]
	ll now=(ll)a[u]+vp[1]-vm[1];
	if(now>=0)p[u]=vp[1],m[u]=vm[1]+now;
	else p[u]=vp[1]-now,m[u]=vm[1];
	f[u]+=p[u]+m[u];
	for(ll x:vp)f[u]-=min(x,p[u]);
	for(ll x:vm)f[u]-=min(x,m[u]);
}
inline void solve(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	cout<<f[1]<<'\n';
	for(int i=1;i<=n;i++)g[i].clear();
}
signed main(){
	int _=read();
	while(_--){
		solve();
	}
	return 0;
}