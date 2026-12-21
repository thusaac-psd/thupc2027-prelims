#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i8 __int128
#define put(x) cerr<<x<<'\n'
void write1(ll x) {if (x < 0) putchar('-'), x = -x;if (x > 9) write1(x / 10);putchar(x % 10 + '0');}
void write(ll x) {static ll sta[35];ll top = 0;do {sta[top++] = x % 10, x /= 10;} while (x);while (top) putchar(sta[--top] + 48);}
ll read() {ll x = 0, w = 1;char ch = 0;while (ch < '0' || ch > '9') {  if (ch == '-') w = -1;ch = getchar();}while (ch >= '0' && ch <= '9') {x = x * 10 + (ch - '0'); ch = getchar(); }return x * w; }
const ll N=2e6+10,inf=0x3f3f3f3f3f3f3f3f;
vector<ll>E[N],to[N];
ll ad[N],dl[N],as;
bool cmpad(ll u,ll v){
	return ad[u]>ad[v]; 
}
bool cmpdl(ll u,ll v){
	return dl[u]>dl[v];
}
ll g[N];

ll n;
ll abss(ll x){
	return x<0?-x:x;
}
void dfs1(ll u,ll fath){
	to[u].clear();
	for(ll i=0;i<E[u].size();i++){
		ll v=E[u][i];if(v==fath)continue;
		to[u].push_back(v);dfs1(v,u);
	} 
}
void dfs(ll u,ll fath){
	ad[u]=dl[u]=0;
	ll sm=g[u];
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];if(v==fath)continue;
		dfs(v,u);
	}
	ll sad=0,sdl=0;
	if(to[u].size()>=2){
		sort(to[u].begin(),to[u].end(),cmpad);
		ll ssm=0;
		for(ll i=1;i<to[u].size();i++)ssm+=ad[to[u][i]];
		sm+=ad[to[u][1]];as-=ssm;ad[u]+=ad[to[u][1]];
		sad+=ad[to[u][0]]-ad[to[u][1]];
		sort(to[u].begin(),to[u].end(),cmpdl);
		ssm=0;
		for(ll i=1;i<to[u].size();i++)ssm+=dl[to[u][i]];
		sm-=dl[to[u][1]];as-=ssm;dl[u]+=dl[to[u][1]];
		sdl+=dl[to[u][0]]-dl[to[u][1]];
	}else if(to[u].size())sad=ad[to[u][0]],sdl=dl[to[u][0]];
	if(sm>0){
		as+=max(0ll,sm-sdl);
		dl[u]+=sm;
	}else{
		as+=max(0ll,-sm-sad);
		ad[u]+=-sm;
	}
//	cerr<<"dfs "<<u<<' '<<ad[u]<<' '<<dl[u]<<'\n';
}
void work(){
	n=read();
	as=0;
	for(ll i=1;i<=n;i++){
		g[i]=read();E[i].clear();
	}
	for(ll i=1;i<n;i++){
		ll u=read(),v=read();
		E[u].push_back(v);E[v].push_back(u);
	}
	dfs1(1,0);
	dfs(1,0);
	cout<<as<<'\n';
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