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
#define N 2000005
int n, a[N];
vector<int> e[N];
ll L[N], R[N];
il void dfs(int x, int fa) {
  for(auto y : e[x]) if(y ^ fa) dfs(y, x);
  vector<ll> p;
  for(auto y : e[x]) if(y ^ fa) p.eb(L[y]), p.eb(R[y]);
  int d = a[x] - a[fa];
  if(p.empty()) {
    int c = max(0, a[x]);
    R[x] = max(c, c - d);
    L[x] = min(c, c - d);
    return ;
  }
  sort(ALL(p));
  R[x] = p.back() - min(0, d); p.pop_back();
  L[x] = p.back() - max(0, d);
}
il void WORK() {
  cin >> n;
  FOR(i, 1, n) cin >> a[i], vector<int>().swap(e[i]);
  FOR(i, 1, n - 1) {
    int x, y; cin >> x >> y;
    e[x].eb(y), e[y].eb(x);
  }
  dfs(1, 0);
  cout << max(0ll, L[1]) + max(0ll, R[1]) << "\n";
  // FOR(i, 1, n) cout << L[i] << " " << R[i] << "\n";
}
int main() {
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int T; cin >> T;
  while(T--) WORK();
  cerr << 1.0 * clock() / CLOCKS_PER_SEC << "\n";
  return 0;
}