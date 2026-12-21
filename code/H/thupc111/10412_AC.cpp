#include <bits/stdc++.h>
#include <cassert>

int main() {
#ifdef LOCAL
  freopen("task.in", "r", stdin);
  freopen("task.out", "w", stdout);
  freopen("task.err", "w", stderr);
#endif

  int test;
  std::cin >> test;
  while (test--) {
    int N;
    std::cin >> N;

    std::vector<long long> A(N);
    for (auto &v: A) { std::cin >> v; }

    static std::vector<std::vector<std::pair<int, long long>>> graph; graph.clear(); 
    graph.resize(2 * N);
    auto Edge = [&](int u, int v, long long w) {
      graph[u].emplace_back(v, w);
      graph[v].emplace_back(u, w);
    };

    for (int i = 0; i < N; i++) { Edge(i, i + N, std::abs(A[i])); }
    for (int i = 1, u, v; i < N; i++) {
      std::cin >> u >> v, u--, v--;
      Edge(u, v, std::abs(A[u] - A[v]));
    }

    long long best;
    auto Find = [&](auto &&self, int u, int prt, long long dis, int &ans) -> void {
      if (dis > best) { best = dis, ans = u; }
      for (auto t: graph[u]) {
        int v;
        long long w;
        std::tie(v, w) = t;
        if (v != prt) { self(self, v, u, dis + w, ans); }
      }
    };

    int x, y;
    best = LLONG_MIN, Find(Find, 0, -1, 0, x);
    best = LLONG_MIN, Find(Find, x, -1, 0, y);
    for (auto v: A) { best = std::max(best, 2 * std::abs(v)); }
    std::cout << best / 2 << '\n';
  }

  return 0;
}