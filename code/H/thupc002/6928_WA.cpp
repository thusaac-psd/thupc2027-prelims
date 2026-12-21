#include <bits/stdc++.h>
#define ll long long
#define N 2100000
using namespace std;
ll ans;
int n, a[N];
vector<int> v[N];

pair<ll, ll> dfs(int x, int f) {
  vector<ll> pos, neg;
  for (auto to : v[x]) {
    if (to == f)
      continue;
    auto [po, ne] = dfs(to, x);
    pos.push_back(po), neg.push_back(ne);
  }
  if (!pos.size() && !neg.size()) {
    ans += abs(a[x]);
    return {a[x] <= 0 ? -a[x] : 0, a[x] >= 0 ? a[x] : 0};
  }
  sort(pos.begin(), pos.end());
  sort(neg.begin(), neg.end());
  ll po, ne;
  pair<ll, ll> cur = {0, 0};
  if (pos.size() > 1) {
    a[x] += pos[pos.size() - 2];
    cur.first += pos[pos.size() - 2];
    for (int i = 0; i <= pos.size() - 2; i++)
      ans -= pos[i];
    po = pos[pos.size() - 1] - pos[pos.size() - 2];
  } else
    po = pos[0];
  if (neg.size() > 1) {
    a[x] -= neg[neg.size() - 2];
    cur.second += neg[neg.size() - 2];
    for (int i = 0; i <= neg.size() - 2; i++)
      ans -= neg[i];
    ne = neg[neg.size() - 1] - neg[neg.size() - 2];
  } else
    ne = neg[0];
  // cout << x << ":" << ans << " " << po << " " << ne << '\n';
  if (a[x] < 0 && po > 0) {
    ll c = min((ll)-a[x], po);
    cur.first += c, a[x] += c, po -= c;
  }
  if (a[x] > 0 && ne > 0) {
    ll c = min((ll)a[x], ne);
    cur.second += c, a[x] -= c, ne -= c;
  }
  ll tmp = min(po, ne);
  cur.first += tmp, cur.second += tmp;
  po -= tmp, ne -= tmp;
  if (a[x] > 0)
    cur.second += a[x], ans += a[x];
  else
    cur.first -= a[x], ans -= a[x];
  return cur;
}
int main() {
  std::ios::sync_with_stdio(0);
  int T;
  cin >> T;
  while (T--) {
    cin >> n;
    for (int i = 1; i <= n; i++)
      cin >> a[i], v[i].clear();
    for (int i = 1; i < n; i++) {
      int a, b;
      cin >> a >> b;
      v[a].push_back(b);
      v[b].push_back(a);
    }
    ans = 0;
    dfs(1, 1);
    cout << ans << '\n';
  }
  return 0;
}
/*
1
3
2 -1 2
1 2
2 3
 */
