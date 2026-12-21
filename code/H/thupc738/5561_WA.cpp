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
int n, a[N], cost[N], l[N], r[N];
vector <int> edge[N];
void dfs(int p, int fa){
  cost[p] = l[p] = r[p] = 0;
  vector <int> arl, arr;
  for (auto to : edge[p]) if (to != fa){
    dfs(to, p);
    cost[p] += cost[to];
    arl.pb(l[to]), arr.pb(r[to]);
  }
  sort(arl.begin(), arl.end()), sort(arr.begin(), arr.end());
  // cerr << p << ' ' << cost[p] << endl;
  for (uint i = 0, rest = arl.size(); i + 1 < arl.size(); i ++, rest --){
    int more = (i == 0 ? arl[i] : arl[i] - arl[i - 1]);
    // cerr << more << ' ';
    cost[p] -= more * (rest - 1), a[p] -= more, l[p] += more;
  }
  // cerr << endl;
  for (uint i = 0, rest = arr.size(); i + 1 < arr.size(); i ++, rest --){
    int more = (i == 0 ? arr[i] : arr[i] - arr[i - 1]);
    // cerr << more << ' ';
    cost[p] -= more * (rest - 1), a[p] += more, r[p] += more;
  }
  // cerr << endl;
  // cerr << cost[p] << endl;
  if (arl.size()){
    int rl = (arl.size() == 1 ? arl[0] : arl.back() - arl[arl.size() - 2]);
    int rr = (arr.size() == 1 ? arr[0] : arr.back() - arr[arr.size() - 2]);
    if (a[p] > 0){
      int use = min(a[p], rl);
      a[p] -= use, rl -= use, l[p] += use;
    }
    if (a[p] < 0){
      int use = min(-a[p], rr);
      a[p] += use, rr -= use, r[p] += use;
    }
    int use = min(rl, rr);
    l[p] += use, r[p] += use;
  }
  cost[p] += abs(a[p]);
  if (a[p] > 0) l[p] += a[p];
  if (a[p] < 0) r[p] += -a[p];
  // cerr << p << ' ' << cost[p] << ' ' << l[p] << ' ' << r[p] << endl;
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