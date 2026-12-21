#include <bits/stdc++.h>
typedef long long ll;
using std::min; using std::max;
#define rd() read<ll>()
#define lowbit(x) -x & x
#define E(i, l, r) for (ll i = l; i <= r; ++ i)
template <typename T> inline T read() {
  T x = 0; bool f = 0; char c = getchar();
  while (c < '0' || c > '9') {if (c == '-') f = 1; c = getchar();}
  while (c >= '0' & c <= '9') x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
  return f ? -x : x;
}
template <typename T> void write(T x) {
  if (x < 0) putchar('-'), x = -x;
  if (x / 10) write(x / 10); putchar((x % 10) ^ 48);
}
namespace pigeon {
  const int N = 2e6 + 5;
  std::vector<int> E[N];
  ll n, a[N], dl[N], dr[N], dm[N], ans;
  void update(ll x, ll &mx1, ll &mx2) {
    if (x > mx1) mx2 = mx1, mx1 = x;
    else if (x > mx2) mx2 = x;
  }
  void dfs(int cur, int fa) {
    ll mx1 = -1e18, mx2 = -1e18, sum = 0;
    for (auto go : E[cur]) {
      if (go == fa) continue;
      dfs(go, cur);
      update(dl[go], mx1, mx2);
      update(dr[go], mx1, mx2);
      sum += dm[go] - dr[go];
    }
    ll A = max(llabs(a[cur]), mx2);
    ll B = max(llabs(a[cur]), mx1);
    ll minx = B + sum;
    if (cur == 1)
      ans = (A + minx) / 2;
    else {
      ll w = llabs(a[fa] - a[cur]);
      dl[cur] = A - w; dr[cur] = B + w;
      dm[cur] = minx + w;
    }
  }
  void Main() {
    n = rd();
    E(i, 1, n) a[i] = rd();
    E(i, 1, n) E[i].clear();
    E(i, 1, n - 1) {
      int x, y;
      x = rd(); y = rd();
      E[x].push_back(y);
      E[y].push_back(x);
    } dfs(1, 0);
    write(ans); puts("");
  }
}
int main() {
  int T = rd();
  while (T --) pigeon::Main();
  return 0;
}