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
int read(){
    int Ca=0;char Cr=' ';int Cf=1;
    while(Cr<'0' || Cr>'9'){Cr=getchar();if(Cr=='-'){Cf=-1;}}
    while(Cr>='0' && Cr<='9'){Ca=Ca*10+Cr-48;Cr=getchar();}
    return Ca*Cf;
}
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
  int l = 0, r = 5e15, st2 = -1;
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
  // cin >> n;
  n = read();
  for (int i = 1; i <= n; i ++) a[i] = read(), edge[i].clear();
  for (int i = 1; i < n; i ++){
    int u = read(), v = read(); //cin >> u >> v;
    edge[u].pb(v), edge[v].pb(u);
  }
  // return;
  dfs(1, 1);
  cout << cost[1] << '\n';
}
signed main(){
  // cin.tie(0)->sync_with_stdio(0);
  int _ = 1; _ = read();//cin >> _;
  while (_ --) solve();
	return 0;
}