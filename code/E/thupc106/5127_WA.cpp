#include <bits/stdc++.h>

using u32 = unsigned; constexpr u32 Lg{20};

u32 n; std::vector<std::pair<u32, u32>> F[Lg], G; std::string A;

void dfs(u32 l, u32 r, u32 d) { if (l != r) { u32 m{(l + r) >> 1}; F[d].emplace_back(l, m); dfs(l, m, d + 1); dfs(m + 1, r, d + 1); } }

signed main(void)
{
  std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> n; dfs(1, n, 0);
  for (u32 i{0}; i < Lg; i++) for (u32 j{0}; j < F[i].size(); j += 2)
  { if (j + 1 < F[i].size()) { G.emplace_back(F[i][j].second + 1, F[i][j + 1].second); } else { G.emplace_back(F[i][j]); } }
  printf("%lu\n", G.size()); for (auto [l, r] : G) { printf("%u %u\n", l, r); } fflush(stdout);
  std::cin >> A; u32 l{1}, r{n}; for (u32 i{0}; i < G.size(); i++) { if (A[i] == '1') { l = std::max(l, G[i].first); r = std::min(r, G[i].second); } } printf("%u", l);
}
