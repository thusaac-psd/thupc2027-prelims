#include<bits/stdc++.h>
using namespace std;
const int N=3005,mod=1e9+7;
typedef pair<int,int> pii;
typedef long long ll;
ll qpow(ll a,ll b){
	ll res = 1;
	for(;b;b>>=1,a=a*a%mod) if(b&1) res = res*a%mod;
	return res;
}
int n,k,l;
vector<int> G[N];
int a[N],vd[N],f[N];
int inv[N],cnt[N];
int rt;
int ans=0;

bool check(int u,int rt,int dep){
	return (make_pair(a[u],u) > make_pair(a[rt],rt)) && (a[u]-a[rt] == dep + k);
}

int dfs1(int u,int f,int d){
	int c = check(u,rt,d);
	for(int v:G[u]){
		if(v==f) continue;
		c += dfs1(v,u,d+1);
	}
	return c;
}
void dfs2(int u,int fa,int d){
	vd[d]=u;
	int c = check(u,rt,d);
	if(c&&l>0) {
		cnt[vd[d-l+1]]++;
	}
	int mul=1;
	if(c&&k==0) mul=2;
	for(int v:G[u]){
		if(v==fa) continue;
		dfs2(v,u,d+1);
		mul=1ll*mul*(1+cnt[v])%mod;
	}
	f[u]=mul;
	for(int v:G[u]){
		if(v==fa) continue;
		f[u]=(f[u]+1ll*mul*inv[1+cnt[v]]%mod*(f[v]-1)%mod+mod)%mod;
	}
	
}

void solve(){
	ans=0;
	cin >> n >> k;
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1,x,y;i<n;i++) {
		cin >> x >> y;
		G[x].push_back(y);
		G[y].push_back(x);
	}
	for(int i=1; i<=n; i++) cin >> a[i];
	if(k>0 || k%2 != 0){
		for(rt=1;rt<=n;rt++){
			ans = (ans + dfs1(rt, 0, 0) + 1)%mod;
		}
	}
	else{
		l = -k/2;
		for(rt=1;rt<=n;rt++){
			for(int j=1;j<=n;j++) cnt[j]=f[j]=0;
			dfs2(rt, 0, 0);
			ans=(ans+f[rt])%mod;
		}
	}
	cout << ans << "\n";
	
}
int main(){
	ios::sync_with_stdio(false);
//	cin.tie(0);
	for(int i=1;i<N;i++) inv[i]=qpow(i,mod-2)%mod;
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}
/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0 
*/