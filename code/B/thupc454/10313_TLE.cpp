#include <bits/stdc++.h>
#define Debug(fmt, args...) fprintf(stderr, "(func %s, line #%d): " fmt, __func__, __LINE__, ##args), fflush(stderr)
#define debug(fmt, args...) fprintf(stderr, fmt, ##args), fflush(stderr)
#define ll long long
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define pii pair<ll, ll>
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ld lower_bound
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define drep(i, a, b) for (int i = (a); i >= (b); i--)
#define U(i, a, b) for (int i = (a); i < (b); i++)
#define ud upper_bound
#define mem(s, k) memset(s, k, sizeof(s))
#define fi first
#define se second
#define ull unsigned long long
#define vi vector <int>
#define fv inline void
#define fn inline static
#define sz(x) (i32)(x.size())
#define bp(x) __builtin_popcount(x)
using u8 = unsigned char; using u16 = unsigned short; using u32 = unsigned; using u64 = unsigned ll;
using i16 = short; using i32 = int; using i64 = ll; using db = long double; using i128 = __int128;
using namespace std;
const i32 mod = 998244353, inv2 = (mod + 1) / 2;
template <typename T> fv chkmax(T &x, T y) { x = x < y ? y : x; }
template <typename T> fv chkmin(T &x, T y) { x = x > y ? y : x; }
fv inc(i32 &x, i32 y) { x = (x + y >= mod ? x + y - mod : x + y); }
fv dec(i32 &x, i32 y) { x = (x - y < 0 ? x - y + mod : x - y); }
fv mul(i32 &x, i32 y) { x = (u64)x * y % mod; }
fn i32 madd(i32 x, i32 y) { return (x + y >= mod ? x + y - mod : x + y); }
fn i32 msub(i32 x, i32 y) { return madd(x, mod - y); }
fn i32 qkpow(i32 a, i32 b) {
  i32 ans = 1;
  for (; b; b >>= 1) {
    if (b & 1) mul(ans, a);
    mul(a, a);
  }
  return ans;
}
char buf[1 << 20], *p1, *p2;
fn char gc() {
	if (p1 == p2) { p1 = buf; p2 = buf + fread(buf, 1, 1<<20, stdin); if (p1 == p2) return EOF; }
	return *p1++;
}
fn i32 readint() {
  i32 x = 0; char c = gc();
  while (!isdigit(c)) c = gc();
  while (isdigit(c)) x = x * 10 + (c - '0'), c = gc();
  return x;
}
fv readString(string &S) {
  char c = gc(); S = "";
  while (c > 'z' || c < 'a') c = gc();
  while (c >= 'a' && c <= 'z') S += c, c = gc();
}
const i32 M = 2e5 + 5, N = 1.5e7 + 5;
bool BG;
i32 n, n0, nd, tot, head[N], nxt[N], dep[N], fail[N];
bitset <N> ed, vis, vist;
u8 ch[N];
string S[M];
fn i32 get(i32 u, u8 c) {
  for (i32 i = head[u]; i; i = nxt[i]) if (ch[i] == c) return i;
  return 0;
}
fv insert(string &S) {
  i32 u = 1;
  for (char x : S) {
    i32 c = x - 'a';
    i32 v = get(u, c);
    if (v) u = v;
    else {
      v = ++tot;
      head[v] = ed[v] = 0, ch[v] = c, dep[v] = dep[u] + 1;
      nxt[tot] = head[u], head[u] = v, u = v;
    }
  }
  if (!nd) nd = u;
  if (!ed[u]) n0++, ed[u] = 1;
}
i32 Q[N], hd, tl, mn = 1e9;
fv build() {
  hd = 1, tl = 0, Q[++tl] = 1;
  while (hd <= tl) {
    i32 u = Q[hd++];
    for (i32 v = head[u]; v; v = nxt[v]) {
      i32 p = fail[u], w = 0;
      while (p && (w = get(p, ch[v])) == 0) p = fail[p];
      fail[v] = w ? w : 1, Q[++tl] = v;
    }
  }
}
i32 _head[M], _nxt[N];
fv push(i32 u) {
  // cerr << "push " << u << "\n";
  if (!vis[u]) Q[++tl] = u, vis[u] = 1;
}
fv extend(i32 u, i32 d) {
  // cerr << "extend " << u << " " << d << "\n";
  for (i32 p = u; p > 1 && !vist[p]; p = fail[p]) {
    vist[p] = 1;
    if (dep[p] >= d) push(p);
    else { _nxt[p] = _head[dep[p]], _head[dep[p]] = p; break; }
  }
}
fn i32 query() {
  if (n0 == 1) return mn;
  rep (i, 1, tot) vis[i] = vist[i] = 0;
  rep (i, 0, mn) _head[i] = 0;
  hd = 1, tl = 0, push(nd);
  i32 num = 0;
  drep (d, mn, 1) {
    for (i32 u = _head[d]; u; u = _nxt[u]) push(u), extend(fail[u], d);
    while (hd <= tl) {
      i32 u = Q[hd++];
      if (ed[u]) {
        if (++num == n0) return d;
        extend(u, d);
      }
      for (i32 v = head[u]; v; v = nxt[v]) push(v);
    }
  }
  return 0;
}
// fn bool check(i32 mid) {
//   rep (i, 1, tot) vis[i] = vist[i] = 0;
//   i32 num = 0;
//   hd = 1, tl = 0, push(nd);
//   while (hd <= tl) {
//     i32 u = Q[hd++];
//     if (ed[u]) {
//       if (++num == n0) return 1;
//       for (i32 p = u; p && dep[p] >= mid && vist[p] == 0; p = fail[p]) {
//         vist[p] = 1, push(p);
//       }
//     }
//     for (i32 v = head[u]; v; v = nxt[v]) push(v);
//   }
//   return 0;
// }
// fn i32 query() {
//   if (n0 == 1) return mn;
//   i32 l = 0, r = mn, ans = -1;
//   while (l <= r) {
//     i32 mid = (l + r) >> 1;
//     if (check(mid)) ans = mid, l = mid + 1;
//     else r = mid - 1;
//   }
//   return ans;
// }
bool ED;
int main() {
  // freopen("1.in", "r", stdin);
  n = readint();
  rep (i, 1, n) readString(S[i]), mn = min(mn, (i32)S[i].size());
  head[1] = n0 = nd = 0, ed[1] = 0, tot = 1;
  rep (i, 1, n) insert(S[i]);
  build();
  i32 ans = query();
  head[1] = n0 = nd = 0, ed[1] = 0, tot = 1;
  rep (i, 1, n) reverse(S[i].begin(), S[i].end());
  rep (i, 1, n) insert(S[i]);
  build();
  ans = min(ans, query());
  printf("%d\n", ans);
  // cerr << (&BG - &ED) / 1024 / 1024 << "\n";
}