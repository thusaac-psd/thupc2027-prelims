/*  _              _     _                                             _       __      __      __   
   / \     _   _  | |_  | |__     ___    _ __   _    ___   _ __ ___   | | __  / /_    / /_    / /_  
  / _ \   | | | | | __| | '_ \   / _ \  | '__| (_)  / __| | '_ ` _ \  | |/ / | '_ \  | '_ \  | '_ \ 
 / ___ \  | |_| | | |_  | | | | | (_) | | |     _  | (__  | | | | | | |   <  | (_) | | (_) | | (_) |
/_/   \_\  \__,_|  \__| |_| |_|  \___/  |_|    (_)  \___| |_| |_| |_| |_|\_\  \___/   \___/   \___/  */
#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
using U = vector < tuple < int, int, int, ll, int > >;
constexpr ll inf = numeric_limits < ll >::max() >> 1;
int n, m, q, pos, fa[200009], sz, s[200009], lst[100009]; ll a[100009], b[100009], ans[100009];
inline int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }
inline void init() { iota(fa, fa + sz + 1, 0); }
inline bool ins(int x)
{
	if ( !( x = find(x) ) ) return false;
	return fa[x] = find(x - 1), true;
}
inline void solve(int l, int r, U us, ll res)
{
	if ( us.empty() ) { fill(ans + l, ans + r + 1, res); return; }
	int md = ( l + r ) >> 1; U usl, usr;
	sz = (int)us.size(), init();
	for ( auto &[lp, rp, c, x, tp] : us )
	{
		c = min(c, sz);
		if ( lp <= l && r <= rp )
			if ( ins(c) ) tp = 1;
			else tp = -1, res = max(res, x);
	}
	if ( l == r ) { ans[l] = res; return; }
	init();
	for ( auto &[lp, rp, c, x, tp] : us ) if ( !tp ) ins(c);
	for ( auto &[lp, rp, c, x, tp] : us ) if ( tp == 1 && !ins(c) ) tp = 0;
	init();
	for ( auto &[lp, rp, c, x, tp] : us ) if ( tp == 1 ) ins(c);
	For(i, 1, sz) s[i] = s[i - 1] + ( find(i) == i );
	for ( auto &[lp, rp, c, x, tp] : us ) if ( !tp )
	{
		if ( lp <= md ) usl.emplace_back(lp, rp, s[c], x, 0);
		if ( rp >  md ) usr.emplace_back(lp, rp, s[c], x, 0);
	}
	solve(l, md, usl, res), solve(md + 1, r, usr, res);
}
int main()
{
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> n >> q; U us; us.reserve(n + q);
	For(i, 1, n) cin >> a[i] >> b[i], b[i] == -1 && ( b[i] = inf );
	For(i, 1, q)
	{
		cin >> pos, us.emplace_back(lst[pos], i - 1, max(0ll, n - a[pos]), b[pos], 0);
		cin >> a[pos] >> b[pos], b[pos] == -1 && ( b[pos] = inf ), lst[pos] = i;
	}
	For(i, 1, n) us.emplace_back(lst[i], q, max(0ll, n - a[i]), b[i], 0);
	sort(us.begin(), us.end(), [&](const auto &x, const auto &y) {
		return get<3>(x) > get<3>(y);
	}), solve(0, q, us, 0);
	For(i, 0, q) cout << ( ans[i] == inf ? -1 : ans[i] ) << '\n';
}