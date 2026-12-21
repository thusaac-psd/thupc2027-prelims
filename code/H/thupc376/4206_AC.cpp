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
const int N = 6e6 + 10;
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
int T, n;
int a[N];
ll dep[N];
vector<int> E[N];
inline void add(int u, int v){
	E[u].push_back(v);
	E[v].push_back(u);
} // 对于一条边，操作包含了两边差不变？那么维护 |a - b| 的直径即可？每次可以将左右两条边 -1 
// 挂两个 0 
inline void dfs(int u, int fa){
	for(auto v : E[u]){
		if(v == fa)
		  continue;
		ll w = abs(a[u] - a[v]);
		dep[v] = dep[u] + w;
		dfs(v, u);
	}
}
inline void solve(){
	n = read();
	for(int i = 1; i <= (3 * n); ++i)
	  E[i].clear();
	for(int i = 1; i <= n; ++i)
	  add(i, i + n), add(i, i + 2 * n), a[i] = read(), a[n + i] = a[n + n + i] = 0;
	for(int u, v, i = 1; i < n; ++i){
		u = read(), v = read();
		add(u, v);
	}
	ll mx = 0, id = 0;
	dfs(1, 1);
	for(int i = 1; i <= (3 * n); ++i){
		if(mx < dep[i]){
			mx = dep[i];
			id = i;
		}
	}
	dep[id] = 0;
	mx = 0;
	dfs(id, id);
	for(int i = 1; i <= (3 * n); ++i){
		if(mx < dep[i]){
			mx = dep[i];
			id = i;
		}
	}
//	putchar('\n');
	write(mx >> 1);
	putchar('\n');
//	putchar('\n');
}
int main(){
	T = read();
	while(T--)
	  solve();
	return 0;
}

