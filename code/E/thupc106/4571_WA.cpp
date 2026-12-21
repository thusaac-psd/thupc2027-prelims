#include <bits/stdc++.h>

using u32 = unsigned;

u32 n, p; std::vector<std::pair<u32, u32>> inr; std::string A;

void dfs(u32 l, u32 r) { if (l != r) { u32 m{(l + r) >> 1}; inr.emplace_back(l, m); dfs(l, m); dfs(m + 1, r); } }
void DFS(u32 l, u32 r, u32 &i, bool t) { if (l == r) { if (t) { p = l; } return; } u32 m{(l + r) >> 1}; bool f{A[i++] == '1'}; DFS(l, m, i, t & f); DFS(m + 1, r, i, t & !f); }

signed main(void)
{
  std::cin.tie(nullptr) -> sync_with_stdio(false); std::cin >> n; dfs(1, n);
  printf("%lu\n", inr.size()); for (auto [l, r] : inr) { printf("%u %u\n", l, r); } fflush(stdout);
  std::cin >> A; u32 i{0}; DFS(1, n, i, true); printf("%u", p); return 0;
}
