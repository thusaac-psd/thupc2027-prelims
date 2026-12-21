/*  _              _     _                                             _       __      __      __   
   / \     _   _  | |_  | |__     ___    _ __   _    ___   _ __ ___   | | __  / /_    / /_    / /_  
  / _ \   | | | | | __| | '_ \   / _ \  | '__| (_)  / __| | '_ ` _ \  | |/ / | '_ \  | '_ \  | '_ \ 
 / ___ \  | |_| | | |_  | | | | | (_) | | |     _  | (__  | | | | | | |   <  | (_) | | (_) | | (_) |
/_/   \_\  \__,_|  \__| |_| |_|  \___/  |_|    (_)  \___| |_| |_| |_| |_|\_\  \___/   \___/   \___/  */
#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
int n, u, v, a[2000009]; ll mx[2000009], ans;
vector < int > g[2000009];
inline void dfs(int u, int fa = 0)
{
	mx[u] = abs(a[u]), ans = max(ans, mx[u] << 1);
	for ( int v : g[u] ) if ( v != fa )
		dfs(v, u), ans = max(ans, mx[u] + mx[v]), mx[u] = max(mx[u], mx[v]);
	if ( fa ) mx[u] += abs(a[u] - a[fa]);
}
inline void work()
{
	cin >> n;
	For(i, 1, n) cin >> a[i], g[i].clear();
	For(i, 2, n) cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
	ans = 0, dfs(1), cout << ans / 2 << '\n';
}
int main()
{
	cin.tie(nullptr) -> sync_with_stdio(false);
	int t; cin >> t; while ( t-- ) work();
}