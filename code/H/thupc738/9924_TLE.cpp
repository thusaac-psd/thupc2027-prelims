#pragma GCC optimize(3)
#pragma GCC target("avx")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-fhoist-adjacent-loads")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#include <bits/stdc++.h>
#define int long long
#define uint unsigned int
#define pii pair <int, int>
#define pb emplace_back
#define root 1, 1, n
#define id(x) (((x) + B - 1) / B)
#define R(x) (min((x) * B, n))
#define L(x) (((x) - 1) * B + 1)
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
#define ld(x) (lower_bound(disc.begin(), disc.end(), x) - disc.begin())
using namespace std;
const int N = 2e6 + 5, K = 31;
int n, a[N], cost[N], t1[N], t2[N];
vector <int> edge[N];
pii get(int id, int t){
  if (a[id] > 0) return {a[id] + t, t};
  return {t, -a[id] + t};
}
void dfs(int p, int fa){
  for (auto to : edge[p]) if (to != fa){
    dfs(to, p);
  }
  auto cul = [&](int t){
    int ret = 2 * t + abs(a[p]);
    for (auto to : edge[p]) if (to != fa){
      auto [l1, r1] = get(p, t);
      auto [l2, r2] = get(to, t1[to]);
      ret += cost[to] - min(l1, l2) - min(r1, r2);
      int d = min(l1 - l2, r1 - r2);
      if (d > 0) ret -= min(d, t2[to] - t1[to]);
    }
    return ret;
  };
  int l = 0, r = 1e10, st2 = -1;
  while (l <= r){
    int mid = (l + r) >> 1;
    int x = cul(mid), y = cul(mid + 1);
    if (y - x == 2) st2 = mid, r = mid - 1;
    else l = mid + 1;
  }
  int st1 = st2;
  l = 0, r = st1 - 1;
  while (l <= r){
    int mid = (l + r) >> 1;
    int x = cul(mid), y = cul(mid + 1);
    if (y - x == 1) st1 = mid, r = mid - 1;
    else l = mid + 1;
  }
  cost[p] = cul(st1), t1[p] = st1, t2[p] = st2;
  // cerr << p << ' ' << cost[p] << ' ' << t1[p] << ' ' << t2[p] << endl;
}
void solve(){
  cin >> n;
  for (int i = 1; i <= n; i ++) cin >> a[i], edge[i].clear();
  for (int i = 1; i < n; i ++){
    int u, v; cin >> u >> v;
    edge[u].pb(v), edge[v].pb(u);
  }
  dfs(1, 1);
  cout << cost[1] << '\n';
}
signed main(){
  cin.tie(0)->sync_with_stdio(0);
  int _ = 1; cin >> _;
  while (_ --) solve();
	return 0;
}