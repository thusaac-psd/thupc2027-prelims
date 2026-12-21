/*  _              _     _                                             _       __      __      __   
   / \     _   _  | |_  | |__     ___    _ __   _    ___   _ __ ___   | | __  / /_    / /_    / /_  
  / _ \   | | | | | __| | '_ \   / _ \  | '__| (_)  / __| | '_ ` _ \  | |/ / | '_ \  | '_ \  | '_ \ 
 / ___ \  | |_| | | |_  | | | | | (_) | | |     _  | (__  | | | | | | |   <  | (_) | | (_) | | (_) |
/_/   \_\  \__,_|  \__| |_| |_|  \___/  |_|    (_)  \___| |_| |_| |_| |_|\_\  \___/   \___/   \___/  */
#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
namespace ST
{
	struct node
	{
		int mn, lz;
		inline void apply(int x) { mn += x, lz += x; }
	}	t[100009 << 2];
	inline int lc(int p) { return p << 1; }
	inline int rc(int p) { return p << 1 | 1; }
	inline int md(int l, int r) { return ( l + r ) >> 1; }
	inline void pu(int p) { t[p].mn = min(t[lc(p)].mn, t[rc(p)].mn); }
	inline void pd(int p) { if ( t[p].lz ) t[lc(p)].apply(t[p].lz), t[rc(p)].apply(t[p].lz), t[p].lz = 0; }
	inline void build(int p, int l, int r)
	{
		if ( l == r ) { t[p].mn = -( l + 1 ); return; }
		build(lc(p), l, md(l, r)), build(rc(p), md(l, r) + 1, r), pu(p);
	}
	inline void add(int p, int l, int r, int lp, int rp, int v)
	{
		if ( l > rp || r < lp ) return;
		if ( lp <= l && r <= rp ) { t[p].apply(v); return; }
		pd(p), add(lc(p), l, md(l, r), lp, rp, v), add(rc(p), md(l, r) + 1, r, lp, rp, v), pu(p);
	}
	inline int fnd(int p, int l, int r, int v)
	{
		if ( t[p].mn >= v ) return -1;
		if ( l == r ) return l;
		pd(p); int res = fnd(lc(p), l, md(l, r), v);
		return ~res ? res : fnd(rc(p), md(l, r) + 1, r, v);
	}
}
using U = vector < tuple < int, int, int, ll > >;
using Q = vector < tuple < int, int, int > >;
constexpr ll inf = numeric_limits < ll >::max() >> 1;
int n, m, q, pos[100009], ans[100009];
pair < ll, ll > a[200009], qwq[100009]; ll d[200009], out;
inline void solve(int l, int r, const U &us, const Q &qs)
{
	if ( qs.empty() ) return;
	if ( l == r ) { for ( auto [x, p, c] : qs ) ans[x] = l; return; }
	int md = ( l + r ) >> 1, pl = 0, pr = 0, mx = -1, cnt = 0; multiset < int > st;
	U usl, usr; Q qsl, qsr;
	for ( auto [t, op, c, x] : us )
		if ( x <= d[md] ) usl.emplace_back(t, op, c, x);
		else usr.emplace_back(t, op, c, x);
	for ( auto [x, p, c] : qs )
	{
		for ( ; pl < (int)usl.size() && get<0>(usl[pl]) <= x ; pl++ ) cnt += get<1>(usl[pl]);
		for ( ; pr < (int)usr.size() && get<0>(usr[pr]) <= x ; pr++ )
		{
			ST::add(1, 0, n, get<2>(usr[pr]), n, get<1>(usr[pr]));
			if ( get<1>(usr[pr]) == 1 ) st.insert(get<2>(usr[pr]));
			else st.erase(st.find(get<2>(usr[pr])));
		}
		int mn = st.empty() ? n : *st.begin(), mx = st.empty() ? -1 : *prev(st.end());
		ST::add(1, 0, n, p, n, c);
		int pos = ST::fnd(1, 0, n, -cnt); if ( ~pos ) pos--; else pos = n;
		ST::add(1, 0, n, p, n, -c);
		if ( pos >= mx ) qsl.emplace_back(x, min(p, mn), c + (int)st.size());
		else qsr.emplace_back(x, p, c + cnt);
	}
	For(i, 0, pr - 1) ST::add(1, 0, n, get<2>(usr[i]), n, -get<1>(usr[i]));
	solve(l, md, usl, qsl), solve(md + 1, r, usr, qsr);
}
int main()
{
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> n >> q;
	For(i, 1, n) cin >> a[i].first >> a[i].second;
	For(i, 1, q) cin >> pos[i] >> a[n + i].first >> a[n + i].second;
	For(i, 1, n + q) if ( !~a[i].second ) a[i].second = inf;
	For(i, 1, n + q) a[i].first = min((ll)n, a[i].first), d[++m] = a[i].second;
	sort(d + 1, d + m + 1), m = unique(d + 1, d + m + 1) - d - 1;
	U us; Q qs;
	For(i, 1, n) qwq[i] = a[i], us.emplace_back(0, 1, qwq[i].first, qwq[i].second);
	For(i, 1, q)
	{
		us.emplace_back(i, -1, qwq[pos[i]].first, qwq[pos[i]].second);
		qwq[pos[i]] = a[n + i], us.emplace_back(i, 1, qwq[pos[i]].first, qwq[pos[i]].second);
	}
	For(i, 0, q) qs.emplace_back(i, n, 0);
	ST::build(1, 0, n), solve(0, m, us, qs);
	For(i, 0, q) out = d[ans[i]], cout << ( out == inf ? -1 : out ) << '\n';
}