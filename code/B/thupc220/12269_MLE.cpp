/*  _              _     _                                             _       __      __      __   
   / \     _   _  | |_  | |__     ___    _ __   _    ___   _ __ ___   | | __  / /_    / /_    / /_  
  / _ \   | | | | | __| | '_ \   / _ \  | '__| (_)  / __| | '_ ` _ \  | |/ / | '_ \  | '_ \  | '_ \ 
 / ___ \  | |_| | | |_  | | | | | (_) | | |     _  | (__  | | | | | | |   <  | (_) | | (_) | | (_) |
/_/   \_\  \__,_|  \__| |_| |_|  \___/  |_|    (_)  \___| |_| |_| |_| |_|\_\  \___/   \___/   \___/  */
#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
template < auto P_ > class MontgomeryModInt
{
	using S = decltype(P_); static_assert(is_same_v < S, int > || is_same_v < S, long > || is_same_v < S, long long >);
	static_assert(P_ & 1 && 0 < P_ && P_ < ( (S)1 << ( sizeof(S) * 8 - 2 ) ));
	using U = conditional_t < is_same_v < S, int >, unsigned, unsigned long long >; using D = conditional_t < is_same_v < S, int >, unsigned long long, __uint128_t >;
	inline constexpr static U uinv(U x) { U y = x; for ( int i = is_same_v < S, int > ? 4 : 5 ; i-- ; ) y *= 2 - x * y; return y; }
	constexpr static U P = P_, P2 = P << 1, R = -uinv(P), R2 = -(D)P % P; static_assert(P * R == -1);
	inline constexpr static U reduce(D x) { return ( x + (U)x * R * (D)P ) >> ( sizeof(U) * 8 ); }
	inline constexpr MontgomeryModInt(U x, int) : v(x) {} U v;
public:
	inline constexpr static S mod() { return P; }
	inline constexpr MontgomeryModInt() : v(0) {}
	inline constexpr MontgomeryModInt(const MontgomeryModInt &x) : v(x.v) {}
	template < class T, enable_if_t < numeric_limits < T >::is_integer, int > = 0 > inline constexpr MontgomeryModInt(T x) : v(reduce((D)R2 * ( numeric_limits < T >::is_signed && x < 0 ? ( ( x + P < 0 ) && ( x %= P ), x + P ) : ( ( sizeof(T) > sizeof(U) && x >= (T)1 << sizeof(U) ) && ( x %= P ), x ) ))) {}
	inline constexpr S val()const { U x = reduce(v); return ( x - P ) >> ( sizeof(U) * 8 - 1 ) ? x : x - P; }
	template < class T, enable_if_t < numeric_limits < T >::is_integer, int > = 0 > explicit inline constexpr operator T()const { return val(); }
	inline constexpr friend bool operator==(const MontgomeryModInt &x, const MontgomeryModInt &y) { return x.val() == y.val(); }
	inline constexpr friend bool operator!=(const MontgomeryModInt &x, const MontgomeryModInt &y) { return x.val() != y.val(); }
	inline constexpr MontgomeryModInt &operator=(const MontgomeryModInt &x) & { v = x.v; return *this; }
	inline constexpr MontgomeryModInt &operator++() & { return *this += 1; }
	inline constexpr MontgomeryModInt operator++(int) & { MontgomeryModInt x = *this; *this += 1; return x; }
	inline constexpr MontgomeryModInt &operator--() & { return *this -= 1; }
	inline constexpr MontgomeryModInt operator--(int) & { MontgomeryModInt x = *this; *this -= 1; return x; }
	inline constexpr MontgomeryModInt operator-()const { return MontgomeryModInt(v ? P2 - v : 0, 0); }
	inline constexpr MontgomeryModInt &operator+=(const MontgomeryModInt &x) & { v += x.v, ( v - P2 ) >> ( sizeof(U) * 8 - 1 ) || ( v -= P2 ); return *this; }
	inline constexpr MontgomeryModInt &operator-=(const MontgomeryModInt &x) & { v -= x.v, v >> ( sizeof(U) * 8 - 1 ) && ( v += P2 ); return *this; }
	inline constexpr MontgomeryModInt &operator*=(const MontgomeryModInt &x) & { v = reduce((D)v * x.v); return *this; }
	inline constexpr MontgomeryModInt &operator/=(const MontgomeryModInt &x) & { return *this *= x.inv(); }
	inline constexpr friend MontgomeryModInt operator+(MontgomeryModInt x, const MontgomeryModInt &y) { return x += y; }
	inline constexpr friend MontgomeryModInt operator-(MontgomeryModInt x, const MontgomeryModInt &y) { return x -= y; }
	inline constexpr friend MontgomeryModInt operator*(MontgomeryModInt x, const MontgomeryModInt &y) { return x *= y; }
	inline constexpr friend MontgomeryModInt operator/(MontgomeryModInt x, const MontgomeryModInt &y) { return x /= y; }
	inline constexpr MontgomeryModInt div2()const { return MontgomeryModInt(( v & 1 ? v + P : v ) >> 1, 0); }
	template < class T, enable_if_t < numeric_limits < T >::is_integer, int > = 0 > inline constexpr MontgomeryModInt qpow(T y)const { MontgomeryModInt x = *this, z = 1; while ( y ) { if ( y & 1 ) z *= x; if ( y >>= 1 ) x *= x; } return z; }
	template < class T, enable_if_t < numeric_limits < T >::is_integer, int > = 0 > inline constexpr friend MontgomeryModInt qpow(const MontgomeryModInt &x, T y) { return x.qpow(y); }
	inline constexpr MontgomeryModInt inv()const { return qpow(P - 2); }
	inline constexpr friend MontgomeryModInt inv(const MontgomeryModInt &x) { return x.inv(); }
	inline friend auto &operator>>(auto &is, MontgomeryModInt &x) { S y; is >> y, x = y; return is; }
	inline friend auto &operator<<(auto &os, const MontgomeryModInt &x) { return os << x.val(); }
};	using MI = MontgomeryModInt < 1145141919810000037 >; // 1000000007 1145141919810000037
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
template < class T, class U > inline auto R(T l, U r)
{
	using V = common_type_t < T, U >;
	if constexpr ( is_integral_v < V > ) return uniform_int_distribution < V >(l, r)(rnd);
	else return uniform_real_distribution < V >(l, r)(rnd);
}
const MI B = MI::mod() / 2 + R(-2333333333ll, 2333333333ll); MI pw[15000009];
inline void init_pw(int x) { *pw = 1; For(i, 1, x) pw[i] = pw[i - 1] * B; }
template < class IT > inline void calc_hash(IT s, int n, MI *h)
{ *h = 0; For(i, 1, n) h[i] = h[i - 1] * B + s[i]; }
template < class IT > inline MI calc_hash(IT s, int n)
{ MI h = 0; For(i, 1, n) h = h * B + s[i]; return h; }
inline MI qry(MI *h, int l, int r) { return h[r] - h[l - 1] * pw[r - l + 1]; }
int n, m, p, q, l, r, md, tot, len[15150009]; char s[15000009]; MI h[15000009];
vector < tuple < ll, int, int > > pre, suf; basic_string < int > g[15150009];
int dfn[15150009], low[15150009], cnt, stk[15150009], top;
bitset < 15150009 > ins, vis;
inline bool tarjan(int u)
{
	vis.set(u), dfn[u] = low[u] = ++cnt, stk[++top] = u, ins.set(u);
	for ( int v : g[u] ) if ( len[v] >= md )
		if ( !vis.test(v) )
		{
			if ( !tarjan(v) ) return false;
			low[u] = min(low[u], low[v]);
		}
		else if ( ins.test(v) ) low[u] = min(low[u], dfn[v]);
	if ( dfn[u] == low[u] )
	{
		int c = 0; do c += stk[top] <= n, ins.reset(stk[top]); while ( stk[top--] != u );
		if ( c && c != n ) return false;
	}
	return true;
}
int main()
{
	cin.tie(nullptr) -> sync_with_stdio(false);
	init_pw(r = 15000000), cin >> n, tot = n;
	For(i, 1, n)
	{
		{ string _; cin >> _, m = (int)_.size(), copy(_.begin(), _.end(), s + 1); }
		r = min(r, m), calc_hash(s, m, h);
		For(j, 1, m) pre.emplace_back(h[j].val(), i, j), suf.emplace_back(qry(h, j, m).val(), i, j);
	}
	sort(pre.begin(), pre.end()), sort(suf.begin(), suf.end()), p = q = 0;
	pre.shrink_to_fit(), suf.shrink_to_fit();
	while ( p < (int)pre.size() && q < (int)suf.size() )
	{
		if ( get<0>(pre[p]) < get<0>(suf[q]) ) { p++; continue; }
		if ( get<0>(pre[p]) > get<0>(suf[q]) ) { q++; continue; }
		ll o = get<0>(pre[p]); len[++tot] = get<2>(pre[p]);
		while ( p < (int)pre.size() && get<0>(pre[p]) == o ) g[tot].push_back(get<1>(pre[p++]));
		while ( q < (int)suf.size() && get<0>(suf[q]) == o ) g[get<1>(suf[q++])].push_back(tot);
	}
	fill(len + 1, len + n + 1, r);
	while ( l < r ) md = ( l + r + 1 ) >> 1,
		ins.reset(), vis.reset(), top = cnt = 0, tarjan(1) ? l = md : r = md - 1;
	cout << l << '\n';
}