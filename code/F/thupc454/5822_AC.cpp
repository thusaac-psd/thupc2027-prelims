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
#define vi vector <ll>
#define fv inline void
#define fn inline static
#define sz(x) (i32)(x.size())
#define bp(x) __builtin_popcount(x)
using u8 = unsigned char; using u16 = unsigned short; using u32 = unsigned; using u64 = unsigned ll;
using i16 = short; using i32 = ll; using i64 = ll; using db = long double; using i128 = __int128;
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
const i32 N = 2e5 + 5;
i32 n, a[N], P[105][105], F[105][105], H[105][105], pw[105][105], cnt2[105][105], cnt3[105][105];
vi S[105][105];
fv solve() {
  i32 sum = 0;
  cin >> n;
  rep (i, 1, n) cin >> a[i], sum += a[i];
  i32 c2 = 1, c3 = 1;
  while (sum % 2 == 0) sum /= 2, c2++;
  while (sum % 3 == 0) sum /= 3, c3++;
  rep (i, 0, c2 + 1) rep (j, 0, c3 + 1) S[i][j].clear(), P[i][j] = F[i][j] = H[i][j] = cnt2[i][j] = cnt3[i][j] = pw[i][j] = 0;
  rep (i, 1, n) {
    i32 x = a[i], t2 = 1, t3 = 1;
    while (x % 2 == 0) x /= 2, t2++;
    while (x % 3 == 0) x /= 3, t3++;
    if (x != sum || t2 > c2 || t3 > c3) return cout << "No\n", void();
    S[t2][t3].pb(i);
  }
  rep (i, 1, c2) {
    pw[i][1] = i == 1 ? 1 : pw[i - 1][1] * 2;
    rep (j, 2, c3) pw[i][j] = pw[i][j - 1] * 3;
  }
  rep (i, 1, c2) {
    rep (j, 1, c3) {
      P[i][j] = P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1] + (i32)S[i][j].size() * pw[i][j];
    }
  }
  P[c2][c3] -= sum * pw[c2][c3];
  rep (i, 1, c3) F[c2][i] = P[c2][i];
  U (i, 1, c2) drep (j, c3 - 1, 1) {
    i128 x = F[i][j + 1] + P[i][j] - P[i][j + 1], y = 6 * pw[i][j];
    i128 s = max((i128)0, F[i - 1][j] - x);
    F[i][j] = x + (s + y - 1) / y * y;
  }
  i32 ans = 0;
  rep (i, 1, c2) rep (j, 1, c3) {
    if (i < c2) {
      i128 x = P[i][j] - F[i][j] - (P[i][j - 1] - F[i][j - 1]), y = 2 * pw[i][j];
      if (x < 0 || x > n * y || x % y) return cout << "No\n", void();
      cnt2[i][j] = x / y;
    }
    if (j < c3) {
      i128 x = F[i][j] - F[i - 1][j], y = 3 * pw[i][j];
      if (x < 0 || x > n * y || x % y) return cout << "No\n", void();
      cnt3[i][j] = x / y;
    }
    ans += cnt2[i][j] + cnt3[i][j];
  }
  cout << "Yes\n" << ans << "\n";
  rep (i, 1, c2) rep (j, 1, c3) {
    rep (k, 1, cnt2[i][j]) {
      cout << "2 ";
      i32 mnid = n + 1, x;
      vi T;
      x = S[i][j].back(), T.pb(x), mnid = min(mnid, x), S[i][j].pop_back();
      x = S[i][j].back(), T.pb(x), mnid = min(mnid, x), S[i][j].pop_back();
      sort(T.begin(), T.end());
      for (i32 x : T) cout << x << " ";
      cout << "\n";
      S[i + 1][j].pb(mnid);
    }
    rep (k, 1, cnt3[i][j]) {
      cout << "3 ";
      i32 mnid = n + 1, x;
      vi T;
      x = S[i][j].back(), T.pb(x), mnid = min(mnid, x), S[i][j].pop_back();
      x = S[i][j].back(), T.pb(x), mnid = min(mnid, x), S[i][j].pop_back();
      x = S[i][j].back(), T.pb(x), mnid = min(mnid, x), S[i][j].pop_back();
      sort(T.begin(), T.end());
      for (i32 x : T) cout << x << " ";
      cout << "\n";
      S[i][j + 1].pb(mnid);
    }
  }
}
int main() {
  IOS;
  i32 T; cin >> T;
  while (T--) solve();
}