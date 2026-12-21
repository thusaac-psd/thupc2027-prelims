#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define pi pair<ll, ll>
#define ls(k) k << 1
#define rs(k) k << 1 | 1
#define fi first
#define se second
using namespace std;
typedef __int128 __;
typedef long double lb;
typedef double db;
typedef unsigned long long ull;
typedef long long ll;
const int N = 2e3 + 10, mod = 1e9 + 7;
inline ll read(){
    ll x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-')
          f = -1;
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = (x << 1) + (x << 3) + (c ^ 48);
        c = getchar();
    }
    return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
// 枚举 S 中最小的 a[l]，然后如果 a[r] - a[l] = dis(l, r) + k 有边
// 以 l 为根，a[r] - a[l] = dep[r] + k
// 选 r1, r2 的话？a[r1] - a[l] = dep[r1] + k, a[r2] - a[l] = dep[r2] + k
// 然后还有 a[r2] - a[r1] = dis(r1, r2) + k(r2 > r1)
// a[r2] - a[r1] = dep[r1] + dep[r2] - 2 * dep[lca] + k
// (a[l] + dep[r2] + k) - (a[l] + dep[r1] + k) = dep[r1] + dep[r2] - 2 * dep[lca] + k
// dep[r2] - dep[r1] = dep[r1] + dep[r2] - 2 * dep[lca] + k
// 2 * dep[r1] - 2 * dep[lca] = -k
// dep[r1] - dep[lca] = -k / 2 = lim
// lim >= 0
// 对于每个点 u，找到 u 跳 lim 次 fa 的点 lca，表示可以选择 r2 > r1 在 lca 的其它子树内？
// lim < 0 坠机和 k 是奇数一起处理 
inline int add(int x, int y){
	return (x + y >= mod) ? (x + y - mod) : (x + y);
}
inline void getadd(int &x, int y){
	x = (x + y >= mod) ? (x + y - mod) : (x + y);
}
struct Node{
	int a, id;
	inline bool operator<(const Node&rhs)const{
		if(a ^ rhs.a)
		  return a < rhs.a;
		return id < rhs.id;
	}
}A[N];
int T, n, k, ans, lim, top;
int p[N], U[N], V[N], fa[N], dep[N], stk[N];
int dp[N], cnt[N];
bool vis[N];
vector<int> E[N];
inline void adde(int u, int v){
	E[u].push_back(v);
	E[v].push_back(u);
}
inline void dfs(int u, int f){
	for(auto v : E[u]){
		if(v == f)
		  continue;
		fa[v] = u;
		dep[v] = dep[u] + 1;
		dfs(v, u);
	}
}
inline void dfs2(int u){
	stk[top++] = u;
	if(!vis[u] && lim && dep[u] >= lim)
	  ++cnt[stk[dep[u] - lim + 1]];
	int a = 0, b = 1;
	for(auto v : E[u]){
		if(v == fa[u])
		  continue;
		dfs2(v);
		a = add(1ll * (1 + cnt[v]) * a % mod, 1ll * b * (dp[v] - 1) % mod);
		b = 1ll * b * (1 + cnt[v]) % mod;
	}
//	cerr << "solve: " << u << ' ' << a << ' ' << b << '\n';
	dp[u] = add(a, b);
	if(!vis[u] && (!lim))
	  dp[u] = 2ll * dp[u] % mod;
	--top;
}
inline void solve(){
	ans = 0;
	n = read(), k = read();
	for(int i = 1; i <= n; ++i)
	  E[i].clear();
	for(int i = 1; i < n; ++i)
	  U[i] = read(), V[i] = read();
	for(int i = 1; i <= n; ++i)
	  A[i] = {(int)read(), i};
	sort(A + 1, A + n + 1);
	for(int i = 1; i <= n; ++i)
	  p[A[i].id] = i;
	for(int u, v, i = 1; i < n; ++i){
		u = p[U[i]], v = p[V[i]];
		adde(u, v);
//		cerr << "edge: " << u << ' ' << v << '\n';
	}
	lim = -(k >> 1);
	for(int u = 1; u <= n; ++u){ // 必选 u 
		dep[u] = 0;
		fa[u] = 0;
		dfs(u, 0);
		int sum = 1;
		for(int v = 1; v <= n; ++v){
			cnt[v] = 0;
			dp[v] = 0;
//			for(auto h : E[v])
//			  cnt[v][h] = 0;
			if(v <= u){
				vis[v] = 1;
				continue;
			}
			if(A[v].a - A[u].a == dep[v] + k)
			  vis[v] = 0, ++sum;
			else
			  vis[v] = 1;
		}
		if((k & 1) || lim < 0){
			getadd(ans, sum);
			continue;
		}
//		cerr << dep[4] + k << ' ' << A[4].a - A[1].a << '\n';
//		for(int v = 1; v <= n; ++v){
//			if(vis[v] || dep[v] < lim)
//			  continue;
////			cerr << v << '\n';
//			int x = v, y = lim, lst = 0;
//			while(y--){
//				lst = x;
//				x = fa[x];
//			}
//			++cnt[x][lst];
//		}
		dfs2(u);
//		cerr << dp[4] << ' ' << cnt[4][3] << '\n';
//		cerr << u << ' ' << dp[u] << '\n';
		getadd(ans, dp[u]);
	}
	write(ans);
	putchar('\n');
}
int main(){
	T = read();
	while(T--)
	  solve();
	return 0;
}
/*
1
4 -2
1 2
2 3
2 4
0 1 0 0
*/