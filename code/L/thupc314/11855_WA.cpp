#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <vector>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

template <int M>
struct static_modint
{
  static constexpr u32 UM = M;
  static_assert(UM < 0x80'00'00'00u);

  u32 v;
  constexpr static_modint() : v(0) {}

  template <typename T, std::enable_if_t<std::is_signed_v<T>>* = nullptr>
  constexpr static_modint(T n) : v((n %= M) < 0 ? n + M : n) {}

  template <typename T, std::enable_if_t<std::is_unsigned_v<T>>* = nullptr>
  constexpr static_modint(T n) : v(n %= UM) {}

  using mint = static_modint;

  static mint raw(u32 v)
  {
    mint res;
    res.v = v;
    return res;
  }

  constexpr u32 val() const { return v; }

  mint operator-() const { return mint::raw(v == 0 ? 0u : UM - v); }

  mint &operator+=(mint a)
  {
    if ((v += a.v) >= UM) v -= UM;
    return *this;
  }
  mint &operator-=(mint a)
  {
    if ((v += UM - a.v) >= UM) v -= UM;
    return *this;
  }
  mint &operator*=(mint a)
  {
    v = (u64)v * a.v % UM;
    return *this;
  }
  mint &operator/=(mint a) { return *this *= a.inv(); }

  friend mint operator+(mint a, mint b) { return a += b; }
  friend mint operator-(mint a, mint b) { return a -= b; }
  friend mint operator*(mint a, mint b) { return a *= b; }
  friend mint operator/(mint a, mint b) { return a /= b; }

  mint pow(u64 n) const
  {
    mint res = 1, base = *this;
    while (n) {
      if (n & 1) res *= base;
      base *= base;
      n >>= 1;
    }
    return res;
  }

  mint inv() const { return pow(UM - 2); }
};

using mint = static_modint<1'000'000'007>;

void solve() {
  int n, K;
  std::cin >> n >> K;

  std::vector<mint> base2(n + 1);
  base2[0] = 1;
  for (int i = 1; i <= n; i++) base2[i] = base2[i - 1] * 2;

  std::vector<std::vector<int>> adj(n);
  for (int i = 1; i < n; i++) {
    int u, v;
    std::cin >> u >> v;
    u--;
    v--;
    adj[u].emplace_back(v);
    adj[v].emplace_back(u);
  }

  std::vector<int> a(n);
  for (int i = 0; i < n; i++) std::cin >> a[i];

  auto solve_le_2 = [&]() {
    int ans = n;
    for (int i = 0; i < n; i++) {
      std::vector<int> dis(n, -1);
      dis[i] = 0;
      std::queue<int> q;
      q.emplace(i);
      while (!q.empty()) {
        auto u = q.front();
        q.pop();
        for (auto v : adj[u]) {
          if (dis[v] != -1) continue;
          dis[v] = dis[u] + 1;
          q.emplace(v);
        }
      }

      for (int j = i + 1; j < n; j++) {
        if (std::abs(a[j] - a[i]) == dis[j] + K) {
          ans++;
        }
      }
    }

    std::cout << ans << std::endl;
  };

  auto solve_general = [&]() {
    mint ans = n;
    int d = -K / 2;

    std::vector<std::vector<int>> vd(n), vd1(n);
    for (int i = 0; i < n; i++) {
      std::vector<int> dis(n, -1);
      dis[i] = 0;
      std::queue<int> q;
      q.emplace(i);
      while (!q.empty()) {
        auto u = q.front();
        q.pop();
        for (auto v : adj[u]) {
          if (dis[v] != -1) continue;
          dis[v] = dis[u] + 1;
          q.emplace(v);
        }
      }

      for (int j = 0; j < n; j++) {
        if (dis[j] == d) {
          vd[i].emplace_back(j);
        } else if (dis[j] == d - 1) {
          vd1[i].emplace_back(j);
        }
      }
    }

    auto calc = [&](int root) -> mint {
      std::vector<int> dep(n, -1), fa(n, -1);
      dep[root] = 0;
      auto dfs1 = [&](auto &&self, int u) -> void {
        for (auto v : adj[u]) {
          if (fa[u] == v) continue;
          dep[v] = dep[u] + 1;
          fa[v] = u;
          self(self, v);
        }
      };
      dfs1(dfs1, root);

      std::map<int, int> cnt, croot;
      mint res = 0;
      auto dfs2 = [&](auto &&self, int u) -> void {
        if (u == root) {
          for (auto v : vd[u]) croot[a[v]]++;
          for (auto v : adj[u]) {
            for (auto w : vd1[v]) {
              if (dep[w] == d) croot[a[v]]--;
            }
            self(self, v);
          }
          for (auto [v, c] : croot) {
            res += base2[c] - 1 - c;
          }
        } else {
          std::map<int, int> ccur;
          for (auto v : vd[u]) {
            ccur[a[v] - dep[u]]++;
          }
          for (auto [v, c] : ccur) {
            res += (base2[c] - 1) * base2[cnt[v]] * (base2[croot[v]] - 1);
          }
          for (auto [v, c] : ccur) {
            cnt[v] += c;
          }

          for (auto v : adj[u]) {
            if (v == fa[u]) continue;
            for (auto w : vd1[v]) {
              if (dep[w] == d + dep[u] - 1) cnt[a[v] - dep[u]]--;
            }
            self(self, v);
          }

          for (auto [v, c] : ccur) {
            cnt[v] -= c;
          }
        }
      };
      dfs2(dfs2, root);
      return res;
    };

    for (int root = 0; root < n; root++) {
      ans += calc(root);
    }
    std::cout << ans.val() << std::endl;
  };

  if (K > 0 || K % 2 != 0) {
    solve_le_2();
  } else {
    solve_general();
  }
}

int main() {
  int t;
  std::cin >> t;
  while (t--) solve();
}
