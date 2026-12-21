#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

constexpr int kN = 2e3 + 1, MOD = 1e9 + 7;

int n, m, K, a[kN], ans, c[kN], c_[kN], p2[kN];
bool v[kN];
vector<int> e[kN], st;

void D0(int x, int _f, int d, int rt) {
  if ((a[x] < a[rt] || a[x] == a[rt] && x < rt) && a[rt] - a[x] == d + K) {
    ++ans;
  }
  for (int i : e[x]) {
    if (i != _f) {
      D0(i, x, d + 1, rt);
    }
  }
}
void D(int x, int _f, int d, int rt) {
  if ((a[x] < a[rt] || a[x] == a[rt] && x < rt) && a[rt] - a[x] == d + K) {
    v[x] = 1;
    if (m <= st.size()) {
      ++c[m ? st[st.size() - m] : x];
      if (m) {
        ++c_[m > 1 ? st[st.size() - (m - 1)] : x];
      }
    }
  }
  st.push_back(x);
  for (int i : e[x]) {
    if (i != _f) {
      D(i, x, d + 1, rt);
    }
  }
  st.pop_back();
}
void C(int x, int _f, int w) {
  ans = (ans + (ll)w * (p2[c[x]] - 1)) % MOD;
  for (int i : e[x]) {
    if (i != _f) {
      C(i, x, (ll)w * p2[c[x] - c_[i]] % MOD);
    }
  }
}

int main() {
  freopen("L.in", "r", stdin);
  freopen("L.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (int i = p2[0] = 1; i < kN; ++i) {
    p2[i] = p2[i - 1] * 2 % MOD;
  }
  int tt = 1;
  cin >> tt;
  for (; tt--;) {
    cin >> n >> K;
    fill_n(e + 1, n, e[0]);
    for (int i = 1, x, y; i < n; ++i) {
      cin >> x >> y;
      e[x].push_back(y), e[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i) {
      cin >> a[i];
    }
    if (K > 0 || (K & 1)) {
      ans = n;
      for (int i = 1; i <= n; ++i) {
        D0(i, 0, 0, i);
      }
      cout << ans << '\n';
      continue;
    }
    ans = n, m = -K / 2;
    for (int i = 1; i <= n; ++i) {
      fill_n(v + 1, n, 0), fill_n(c + 1, n, 0), fill_n(c_ + 1, n, 0);
      D(i, 0, 0, i);
      // for (int j = 1; j <= n; ++j) {
      //   cerr << v[j] << ' ';
      // }
      // cerr << endl;
      C(i, 0, 1);
    }
    cout << ans << '\n';
  }
  return 0;
}