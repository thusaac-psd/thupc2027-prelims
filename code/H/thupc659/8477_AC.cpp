#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i8 __int128
#define put(x) cerr<<x<<'\n'
void write1(ll x) {if (x < 0) putchar('-'), x = -x;if (x > 9) write1(x / 10);putchar(x % 10 + '0');}
void write(ll x) {static ll sta[35];ll top = 0;do {sta[top++] = x % 10, x /= 10;} while (x);while (top) putchar(sta[--top] + 48);}
ll read() {ll x = 0, w = 1;char ch = 0;while (ch < '0' || ch > '9') {  if (ch == '-') w = -1;ch = getchar();}while (ch >= '0' && ch <= '9') {x = x * 10 + (ch - '0'); ch = getchar(); }return x * w; }
const ll N=2e6+10,inf=0x3f3f3f3f3f3f3f3f;
vector<ll>to[N];
ll f1[N],f2[N],a[N];
void dfs(ll u,ll fath){
	ll mx=-inf,mxx=-inf;
	ll mxsam=0;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];if(v==fath)continue;
		dfs(v,u);
		ll cs1=max(0ll,a[v])-max(0ll,a[u]),cs2=max(0ll,-a[v])-max(0ll,-a[u]);
		ll w1=max(cs1,cs2),w2=cs1+cs2;
		ll g=w1+f1[v];
		if(g>mx){
			mxx=mx;mx=g;
		}else if(g>mxx)mxx=g;
		mxsam=max(mxsam,w2+f2[v]);
	}
	f1[u]=max(0ll,mx);
	f2[u]=max(mx,mxsam);
	if(mxx!=-inf)f2[u]=max(f2[u],mx+mxx);
}
ll abss(ll x){
	return x<0?-x:x;
}
ll n;
void work(){
	n=read();
	for(ll i=1;i<=n;i++){
		a[i]=read();to[i].clear();
	}
	for(ll i=1;i<n;i++){
		ll u=read(),v=read();
		to[u].push_back(v);to[v].push_back(u);
	}
	dfs(1,0);
	cout<<abss(a[1])+f2[1]<<'\n';
}
int main(){
	ll t=read();while(t--)work();
}
/*
1
4
0 1 1 1
1 2
1 3
1 4
*/