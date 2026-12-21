#include <bits/stdc++.h>

using u32 = unsigned; constexpr u32 Lg{20};

u32 n, k[Lg], p; std::vector<std::pair<u32, u32>> F[Lg], G; std::string A, B[Lg];

void dfs(u32 l, u32 r, u32 d) { if (l != r) { u32 m{(l + r) >> 1}; F[d].emplace_back(l, m); dfs(l, m, d + 1); dfs(m + 1, r, d + 1); } }
void DFS(u32 l, u32 r, u32 d, bool t)
{ if (l == r) { if (t) { p = l; } return; } u32 m{(l + r) >> 1}; bool f{B[d][k[d]++] == '1'}; DFS(l, m, d + 1, t & f); DFS(m + 1, r, d + 1, t & !f); }

signed main(void)
{
  std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> n; dfs(1, n, 0);
  for (u32 i{0}; i < Lg; i++) for (u32 j{0}; j < F[i].size(); j += 2)
  { if (j + 1 < F[i].size()) { G.emplace_back(F[i][j].second + 1, F[i][j + 1].second); } else { G.emplace_back(F[i][j]); } }
  printf("%lu\n", G.size()); for (auto [l, r] : G) { printf("%u %u\n", l, r); } fflush(stdout); std::cin >> A;
  for (u32 i{0}, t{0}; i < Lg; i++) for (u32 j{0}; j < F[i].size(); j += 2)
  { if (j + 1 < F[i].size()) { B[i] += ((A[t++] == '1') ? "01" : "10"); } else { B[i] += A[t++]; } }
  DFS(1, n, 0, true); printf("%u", p);
}
