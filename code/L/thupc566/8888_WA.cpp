#include<bits/stdc++.h>
#define pb push_back
#define popcnt __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 2005;
const ll MOD = 1e9+7;
int a[N], dep[N], rk[N], p[N], n, k;
ll dp[N][N], sum[N], add[N], ans;
vint to[N];

void dfs(int u, int f, int rt){
	dep[u] = dep[f]+1, sum[u] = dp[u][rt];
	for (int v: to[u]){
		if (v == f) continue;
		dfs(v, u, rt), sum[u] += sum[v];
	}
}

inline void brute(){
	for (int i = 1;i<=n;i++){
		dfs(i, 0, i), ans++;
		for (int j = 1;j<=n;j++){
			if (rk[i]>rk[j] && a[i]-a[j] == dep[j]+k) ans++;
		}
	}
	printf("%lld\n", ans);
}

inline bool cmp(int x, int y){return a[x]<a[y];}

void dfs2(int u, int f, int rt){
	// printf("%d %d: %d %d\n", rt, u, a[rt]-a[u], dep[u]-2*k);
	if (rk[rt]>rk[u] && a[rt]-a[u] == dep[u]-2*k){
		dp[rt][u] = (add[u]+1)%MOD;
	}
	for (int v: to[u]){
		if (v == f) continue;
		if (dep[u] == k) add[v] = sum[u]-sum[v];
		else add[v] = add[u];
		dfs2(v, u, rt);
	}
}

inline void cal(int u){
	dfs(u, 0, u);
	add[u] = 0;
	dfs2(u, 0, u);
}

inline void solve(){
	read(n, k); int u, v; dep[0] = -1; ans = 0;
	for (int i = 1;i<=n;i++){
		to[i].clear(), p[i] = i;
		memset(dp[i], 0, sizeof(dp[i]));
	}
	for (int i = 1;i<n;i++) read(u, v), to[u].pb(v), to[v].pb(u);
	for (int i = 1;i<=n;i++) read(a[i]);
	sort(p+1, p+n+1, cmp);
	for (int i = 1;i<=n;i++) rk[p[i]] = i;
	if (k>0 || k%2){
		brute();
		return;
	}
	k = (-k)/2;
	for (int _ = n, i;_>=1;_--){
		i = p[_];
		cal(i);
	}
	ll ans = n;
	for (int i = 1;i<=n;i++){
		for (int j = 1;j<=n;j++) (ans += dp[i][j]) %= MOD;//, printf("dp %d %d %lld\n", i, j, dp[i][j]);
	}
	printf("%lld\n", ans);
}

int main(){
	int t; read(t); while (t--) solve();
	return 0;
}