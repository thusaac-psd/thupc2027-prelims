#include <bits/stdc++.h>
using namespace std;

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);

  int n, m;
  cin >> n >> m;
  vector<tuple<int64_t, int, int>> edges(m);
  for (int i = 0; i < m; ++i) cin >> get<1>(edges[i]) >> get<2>(edges[i]) >> get<0>(edges[i]);
  sort(edges.begin(), edges.end());

  vector<set<int>> points(n + 1);
  for (int i = 0; i < m; ++i) {
    const auto &[_, u, v] = edges[i];
    points[u].emplace(i), points[v].emplace(i);
  }

  int s, l;
  cin >> s >> l;
  vector<int> Q(l);
  for (int i = 0; i < l; ++i) cin >> Q[i], points[Q[i]].emplace(m);

  int unknow = m - n + l;
  int64_t sum = 0;
  for (int i = 0; i < m && unknow; ++i) {
    const auto &[w, u, v] = edges[i];
    if (points[u].size() == 1 || points[v].size() == 1) continue;
    sum += w, --unknow;
    points[u].erase(i), points[v].erase(i);
  }
  cout << sum << '\n';
  return 0;
}