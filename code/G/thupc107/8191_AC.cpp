#include <bits/stdc++.h>

using namespace std;
using LL = long long;

const int kMaxN = 3e5 + 5;

struct E {
  LL u, v, w;

  bool operator<(const E& a) const {
    return w > a.w;
  }
} e[kMaxN];

LL l[kMaxN], r[kMaxN], w[kMaxN], vis[kMaxN], op[kMaxN], n, m;
LL q[kMaxN], v[kMaxN], fa[kMaxN], ql, qr, s, len, tot;
vector<int> g[2][kMaxN];

int Find(int x) {
  return fa[x] == x ? x : fa[x] = Find(fa[x]);
}

void BFS(int o) {
  for (int x; ql <= qr; ql++) {
    x = q[ql];
    for (int i : g[o][x]) {
      int to = o ? l[i] : r[i];
      op[i]++;
      if (!vis[to]) {
        vis[to] = 1;
        q[++qr] = to;
      }
    }
  }
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> n >> m;
  LL sum = 0;
  for (int i = 1; i <= m; i++) {
    cin >> l[i] >> r[i] >> w[i];
    g[0][l[i]].push_back(i);
    g[1][r[i]].push_back(i);
  }
  cin >> s >> len;
  ql = 1, qr = 0, vis[q[++qr] = s] = 1;
  BFS(0);
  ql = 1, qr = 0;
  fill(vis + 1, vis + n + 1, 0);
  ql = 1, qr = 0;
  for (int i = 1, x; i <= len; i++) {
    cin >> x;
    v[q[++qr] = x] = 1;
    vis[x] = 1;
  }
  BFS(1);
  for (int i = 1; i <= m; i++) {
    if (op[i] >= 2) {
      e[++tot] = {v[l[i]] ? n + 1 : l[i], v[r[i]] ? n + 1 : r[i], w[i]};
      sum += w[i];
    }
  }
  for (int i = 1; i <= n + 1; i++) {
    fa[i] = i;
  }
  sort(e + 1, e + tot + 1);
  LL ans = 0;
  for (int i = 1; i <= tot; i++) {
    // cout << e[i].u << " " << e[i].v << " ???\n";
    if (Find(e[i].u) != Find(e[i].v)) {
      fa[Find(e[i].u)] = Find(e[i].v);
      ans += e[i].w;
    }
  }
  cout << sum - ans;
  return 0;
}