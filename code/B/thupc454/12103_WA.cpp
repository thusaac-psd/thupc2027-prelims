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
i32 n, res, n0, nd, tot, dep[N], fail[N];
bitset <N> ed, vis, vist;
string S[M];
char siz[N];
int son[N][2], *as[N];
u32 bs[N];
u8 ch[N][2], ew[N];
fn i32 get(i32 u, u8 c) {
  if(siz[u] <= 2) {
    rep(i, 0, siz[u] - 1) if(ch[u][i] == c) return son[u][i];
    return 0;
  }
  return as[u][c];
}
fv insert(string &S) {
  i32 u = 1;
  for (char x : S) {
    i32 c = x - 'a';
    i32 v = get(u, c);
    if (v) u = v;
    else {
      v = ++tot, siz[u]++;
      if(siz[v] >= 3) delete as[v];
      siz[v] = 0, bs[v] = 0;
      if(siz[u] > 2) {
        if(siz[u] == 3) {
          as[u] = new int [26];
          memset(as[u], 0, 26 << 2);
          rep(i, 0, 1) as[u][ch[u][i]] = son[u][i];
        }
        as[u][c] = v;
      } else son[u][siz[u] - 1] = v, ch[u][siz[u] - 1] = c;
      dep[v] = dep[u] + 1;
    bs[u] |= (1 << c);
      u = v;
    }
    ew[v] = c;
  }
  if (!nd) nd = u;
  if (!ed[u]) n0++, ed[u] = 1;
}
i32 Q[N], bel[N], hd, tl, mn = 1e9;
fv build() {
  hd = 1, tl = 0, Q[++tl] = 1;
  while (hd <= tl) {
    i32 u = Q[hd++];
    if(siz[u] <= 2) {
      rep(i, 0, siz[u] - 1) {
        int v = son[u][i];
        i32 p = fail[u], w = 0;
        while (p && (w = get(p, ew[v])) == 0) p = fail[p];
        fail[v] = w ? w : 1, Q[++tl] = v;
      }
    } else {
      u32 zz = bs[u];
      while(zz) {
        int i = __builtin_ctz(zz);
        int v = as[u][i];
        i32 p = fail[u], w = 0;
        while (p && (w = get(p, ew[v])) == 0) p = fail[p];
        fail[v] = w ? w : 1, Q[++tl] = v;
        zz ^= (1 << i);
      }
    }
    // for (i32 v = head[u]; v; v = nxt[v]) {
    //   i32 p = fail[u], w = 0;
    //   while (p && (w = get(p, ch[v])) == 0) p = fail[p];
    //   fail[v] = w ? w : 1, Q[++tl] = v;
    // }
  }
}
i32 _head[M], _nxt[N];
fv push(i32 u) {
  u = bel[u];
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
  drep (u, tot, 1) {
    i32 v = son[u][0];
    bel[u] = (u != 1 && !ed[u] && siz[u] == 1) ? bel[v] : u;
  }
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
      if(siz[u] <= 2) {
        rep(i, 0, siz[u] - 1) push(son[u][i]);
      } else {
        u32 zz = bs[u];
        while(zz) {
          int i = __builtin_ctz(zz);
          int v = as[u][i];
          push(v),
          zz ^= (1 << i);
        }
      }
      // for (i32 v = head[u]; v; v = nxt[v]) push(v);
    }
  }
  return 0;
}
bool ED;
int main() {
  // freopen("1.in", "r", stdin);
  n = readint();
  rep (i, 1, n) readString(S[i]), mn = min(mn, (i32)S[i].size());
  n0 = nd = res = 0, ed[1] = 0, tot = 1;
  rep (i, 1, n) insert(S[i]);
  build();
  i32 ans = query();
  n0 = nd = res = 0, ed[1] = 0, tot = 1;
  rep (i, 1, n) reverse(S[i].begin(), S[i].end());
  rep (i, 1, n) insert(S[i]);
  build();
  ans = min(ans, query());
  printf("%d\n", ans);
  // cerr << (&BG - &ED) / 1024 / 1024 << "\n";
}