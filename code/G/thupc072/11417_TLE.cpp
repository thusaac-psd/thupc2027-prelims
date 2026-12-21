#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
#define eb emplace_back
//fast IO
#define _r return *this
#define _o &operator
namespace IO { const int _S = 1 << 21; char b[_S], *p1 = b, *p2 = b, pb[_S], *pp = pb; 
    void fl() { fwrite(pb, 1, pp - pb, stdout), pp = pb; }
    struct fr { char gc() { if (p1 == p2) p2 = (p1 = b) + fread(b, 1, _S, stdin); return p1 == p2 ? ' ' : *p1++; }
        fr _o>>(char &c) { do c = gc(); while (c == ' ' || c == '\n' || c == '\r' || c == '\t'); _r; } 
        template <class T> fr _o>>(T &x) { char c = gc(); T f = 1; for (x = 0; !isdigit(c);) (c == '-' ? f = -1 : 1),
            c = gc(); while (isdigit(c)) x = (x * 10) + (c ^ 48), c = gc(); x *= f; _r; } fr() {} } in; 
    struct fw { void pt(char c) { *pp++ = c; if (pp - pb == _S) fl(); } fw _o<<(char c) { pt(c); _r; }
        template <class T> fw _o<<(T x) { if (!x) { pt(48); _r; } if(x < 0) pt('-'), x = -x;
            static int s[64], t; t = 0; while (x) s[++t] = x % 10, x /= 10; while (t) pt(s[t--] + 48); _r; }
        fw _o<<(const char *s) { int c = 0; while (s[c]) pt(s[c++]); _r; }  fw() {} } out; 
struct fe { ~fe() { fl(); } } fls; } using IO::in; using IO::out;
#undef _r
#undef _o
//end fast IO
// https://www.luogu.com.cn/paste/iof9gphx
using namespace std;
using ll = long long;
constexpr int N{300005};
int n, m, s, k, a[N], fa[N];
ll ans;
vector<int> e[N], re[N];
bitset<N> v1, v2;
int f(int x)
{
	return x == fa[x] ? x : fa[x] = f(fa[x]);
}
void dfs(int u)
{
	if(v1[u])
		return;
	v1[u] = 1;
	for(int v : e[u])
		dfs(v);
}
void rdfs(int u)
{
	if(v2[u])
		return;
	v2[u] = 1;
	for(int v : re[u])
		rdfs(v);
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	in >> n >> m;
	vector<tuple<int, int, int>> es(m);
	for(auto& [w, u, v] : es)
		in >> u >> v >> w, e[u].eb(v), re[v].eb(u);
	in >> s >> k;
	dfs(s);
	rep(i, 1, n)
		fa[i] = i;
	rep(i, 1, k)
	{
		in >> a[i];
		if(!v1[a[i]])
			--i, --k;
	}
	rep(i, 1, k)
		rdfs(a[i]);
	rep(i, 2, k)
		fa[f(a[i])] = f(a[1]);
	sort(es.begin(), es.end(), greater<tuple<int, int, int>>());
	for(auto [w, u, v] : es) if(v1[u] && v2[u] && v1[v] && v2[v])
	{
		ans += w;
		if(f(u) != f(v))
			fa[f(u)] = f(v), ans -= w;
	}
	out << ans << "\n";
	return 0;
}