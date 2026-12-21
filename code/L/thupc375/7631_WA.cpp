#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

template<typename T>
constexpr T qmi(T a, u64 b) {
  T res = 1;
  for (; b; b /= 2, a *= a) {
    if (b % 2) {
      res *= a;
    }
  }
  return res;
}

template<u32 P>
constexpr u32 mulMod(u32 a, u32 b) {
  return 1ULL * a * b % P;
}

template<u64 P>
constexpr u64 mulMod(u64 a, u64 b) {
  u64 res = a * b - u64(1.L * a * b / P - 0.5L) * P;
  res %= P;
  return res;
}

template<typename U, U P>
struct ModIntBase {
  U x;
  constexpr ModIntBase() : x {0} {}
  template<typename T>
  constexpr ModIntBase(T x) : x {norm(x % T {P})} {}
  constexpr U norm(U x) const {
    if ((x >> (8 * sizeof(U) - 1) & 1) == 1) {
      x += P;
    }
    if (x >= P) {
      x -= P;
    }
    return x;
  }
  constexpr U val() const {
    return x;
  }
  constexpr ModIntBase operator-() const {
    ModIntBase res;
    res.x = norm(P - x);
    return res;
  }
  constexpr ModIntBase inv() const {
    assert(x != 0);
    return qmi(*this, P - 2);
  }
  constexpr ModIntBase &operator*= (ModIntBase v) & {
    x = mulMod<P>(x, v.x);
    return *this;
  }
  constexpr ModIntBase &operator+= (ModIntBase v) & {
    x = norm(x + v.x);
    return *this;
  }
  constexpr ModIntBase &operator-= (ModIntBase v) & {
    x = norm(x - v.x);
    return *this;
  }
  constexpr ModIntBase &operator/= (ModIntBase v) & {
    return *this *= v.inv();
  }
  friend constexpr ModIntBase operator- (ModIntBase a, ModIntBase b) {
    ModIntBase res = a;
    res -= b;
    return res;
  }
  friend constexpr ModIntBase operator+ (ModIntBase a, ModIntBase b) {
    ModIntBase res = a;
    res += b;
    return res;
  }
  friend constexpr ModIntBase operator* (ModIntBase a, ModIntBase b) {
    ModIntBase res = a;
    res *= b;
    return res;
  }
  friend constexpr ModIntBase operator/ (ModIntBase a, ModIntBase b) {
    ModIntBase res = a;
    res /= b;
    return res;
  }
  friend constexpr std::ostream &operator<< (std::ostream& os, const ModIntBase& a) {
    return os << a.val();
  }
  friend constexpr bool operator== (ModIntBase a, ModIntBase b) {
    return a.val() == b.val();
  }
  friend constexpr bool operator!= (ModIntBase a, ModIntBase b) {
    return a.val() != b.val();
  }
};

template<u32 P>
using ModInt = ModIntBase<u32, P>;
 
template<u64 P>
using ModInt64 = ModIntBase<u64, P>;

constexpr u32 P = 1E9 + 7;
using mint = ModInt<P>;

void solve() {
  int n, k;
  std::cin >> n >> k;

  std::vector<std::vector<int>> adj(n);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    u--;
    v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  std::vector<int> a(n);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }

  mint ans = 0;
  for (int rt = 0; rt < n; rt++) {
    int cnt = 0;
    std::vector<int> dep(n), in(n), out(n), id(n);
    std::vector<int> vis(n), siz(n);
    std::vector<std::vector<std::array<int, 2>>> vec(n + 1);
    auto dfs = [&](auto self, int x, int p) -> void {
      id[cnt] = x;
      in[x] = cnt++;
      for (auto y : adj[x]) {
        if (y == p) {
          continue;
        }
        dep[y] = dep[x] + 1;
        int t = dep[y] + a[rt] + k;
        if (a[y] == t && (t > a[rt] || t == a[rt] && rt < y)) {
          vis[y] = 1;
          siz[y]++;
        }
        self(self, y, x);
        siz[x] += siz[y];
        if (vis[y]) {
          vec[dep[y]].push_back({in[y], y});
        }
      }
      out[x] = cnt;
    };
    dfs(dfs, rt, -1);

    auto calc0 = [&](int l, int r, int x) {
      l = lower_bound(vec[x].begin(), vec[x].end(), std::array{l, 0}) - vec[x].begin();
      r = lower_bound(vec[x].begin(), vec[x].end(), std::array{r, 0}) - vec[x].begin();
      return r - l;
    };

    auto calc1 = [&](int l, int r, int x) {
      l = lower_bound(vec[x].begin(), vec[x].end(), std::array{l, 0}) - vec[x].begin();
      r = lower_bound(vec[x].begin(), vec[x].end(), std::array{r, 0}) - vec[x].begin();
      int ans = 0;
      for (int i = l; i < r; i++) {
        auto [_, y] = vec[x][i];
        ans += siz[y];
      }
      return ans;
    };

    std::vector<mint> f(n);
    auto dfs1 = [&](auto self, int x, int p) -> void {
      for (auto y : adj[x]) {
        if (y == p) {
          continue;
        }
        self(self, y, x);
      }
      if (k % 2 == 1) {
        for (auto y : adj[x]) {
          if (y == p) {
            continue;
          }
          f[x] += f[y];
        }
        f[x] += vis[x];
      } else {
        int w = dep[x] - k / 2;
        if (dep[x] == w) {
          for (auto y : adj[x]) {
            if (y == p) {
              continue;
            }
            f[x] += f[y];
          }
          if (vis[x]) {
            f[x] = f[x] * 2 + 1;
          }
        } else if (dep[x] < w && w < n) {
          mint g[2] {};
          g[0] = 1;
          for (auto y : adj[x]) {
            if (y == p) {
              continue;
            }
            mint p = calc0(in[y], out[y], w), q = f[y] - siz[y] + calc1(in[y], out[y], w + 1);
            g[1] = g[1] * p + g[0] * q;
            g[0] = g[0] * p;
          }
          f[x] = g[0] + g[1] + vis[x];
        } else {
          for (auto y : adj[x]) {
            if (y == p) {
              continue;
            }
            f[x] += f[y];
          }
          f[x] += vis[x];
        }
      }
    };
    dfs1(dfs1, rt, -1);

    if (k % 2 == 1) {
      for (auto y : adj[rt]) {
        ans += f[y];
      }
    } else {
      int w = -k / 2;
      if (w == 0) {
        for (auto y : adj[rt]) {
          ans += f[y];
        }
      } else if (w > 0 && w < n) {
        mint g[2] {};
        g[0] = 1;
        for (auto y : adj[rt]) {
          mint p = calc0(in[y], out[y], w), q = f[y] - siz[y] + calc1(in[y], out[y], w + 1);
          g[1] = g[1] * p + g[0] * q;
          g[0] = g[0] * p;
        }
        ans += g[0] + g[1];
      } else {
        for (auto y : adj[rt]) {
          ans += f[y];
        }
      }
    }
  }
  std::cout << ans + n << "\n";
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}