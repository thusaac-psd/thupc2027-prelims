#include <bits/stdc++.h>
#define db double
#define il inline
#define re register
#define ll long long
#define ui unsigned
#define ull ui ll
#define i128 __int128
#define pii pair<int, int>
#define fi first
#define se second
#define eb emplace_back
#define SZ(v) (int)v.size()
#define ALL(v) v.begin(), v.end()
#define mems(v, x) memset(v, x, sizeof(v))
#define memc(a, b) memcpy(a, b, sizeof(a))
#define FOR(i, L, R) for(re int i = (L); i <= (R); ++i)
#define ROF(i, R, L) for(re int i = (R); i >= (L); --i)
#define LS i << 1, l, mid
#define RS i << 1 | 1, mid + 1, r
#define popc(x) __builtin_popcount(x)
#define popcll(x) __builtin_popcountll(x)
using namespace std;
template<class T> il void chkmax(T &x, T y) {(x < y) && (x = y);}
template<class T> il void chkmin(T &x, T y) {(x > y) && (x = y);}
#define N 300005
int n, m;
struct edge {
  int x, y, w;
  il bool operator < (const edge &t) const {
    return w > t.w;
  }
} edg[N];
vector<int> e[N], rev[N];
bool vs[N], vt[N];
il void dfs1(int x) {
  if(vs[x]) return ; vs[x] = 1;
  for(auto y : e[x]) dfs1(y);
}
il void dfs2(int x) {
  if(vt[x]) return ; vt[x] = 1;
  for(auto y : rev[x]) dfs2(y);
}
int f[N];
il int F(int x) {return f[x] ^ x ? f[x] = F(f[x]) : x;}
il void merge(int x, int y) {f[F(x)] = F(y);}
int main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  cin >> n >> m;
  FOR(i, 1, m) {
    int x, y, w;
    cin >> x >> y >> w;
    edg[i] = {x, y, w};
    e[x].eb(y);
    rev[y].eb(x);
  }
  int s, l;
  cin >> s >> l;
  while(l--) {
    int x; cin >> x;
    e[x].eb(n + 1);
    rev[n + 1].eb(x);
  }
  dfs1(s), dfs2(n + 1);
  vector<edge> h;
  FOR(i, 1, m) if(vs[edg[i].x] && vt[edg[i].y]) h.eb(edg[i]);
  sort(ALL(h));
  FOR(i, 1, n + 1) f[i] = i;
  for(auto x : rev[n + 1]) f[x] = n + 1;
  ll res = 0;
  for(auto t : h) {
    // cout << t.x << " " << t.y << " " << t.w << "\n";
    if(F(t.x) ^ F(t.y)) merge(t.x, t.y);
    else res += t.w;
  }
  cout << res;
  cerr << 1.0 * clock() / CLOCKS_PER_SEC << "\n";
  return 0;
}