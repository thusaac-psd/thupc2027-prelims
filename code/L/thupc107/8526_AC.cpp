#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

constexpr int kN = 2e3 + 1, MOD = 1e9 + 7;

int n, m, K, a[kN], ans, c[kN], c_[kN], p2[kN], iv[kN];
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
  st.push_back(x);
  if ((a[x] < a[rt] || a[x] == a[rt] && x < rt) && a[rt] - a[x] == d + K) {
    v[x] = 1;
    if (m < st.size()) {
      ++c[st[st.size() - 1 - m]];
      if (m) {
        ++c_[st[st.size() - m]];
      }
    }
  }
  for (int i : e[x]) {
    if (i != _f) {
      D(i, x, d + 1, rt);
    }
  }
  st.pop_back();
}
void C0(int x, int _f, int w) {
  if (v[x]) {
    ans = (ans + p2[w]) % MOD;
    ++w;
  }
  for (int i : e[x]) {
    if (i != _f) {
      C0(i, x, w);
    }
  }
}
void C(int x, int _f, int w) {
  int s = 1;
  for (int i : e[x]) {
    if (i != _f) {
      s = (ll)s * (c_[i] + 1) % MOD;
    }
  }
  // cerr << x << ' ' << _f << ' ' << w << ' ' << s << endl;
  ans = (ans + (ll)w * (s - 1)) % MOD;
  for (int i : e[x]) {
    if (i != _f) {
      int _s = (ll)s * iv[c_[i] + 1] % MOD;
      C(i, x, (ll)w * _s % MOD);
    }
  }
}

int main() {
  // freopen("L.in", "r", stdin);
  // freopen("L.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  for (int i = p2[0] = 1; i < kN; ++i) {
    p2[i] = p2[i - 1] * 2 % MOD;
  }
  iv[1] = 1;
  for (int i = 2; i < kN; ++i) {
    iv[i] = (ll)(MOD - MOD / i) * iv[MOD % i] % MOD;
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
      if (K == 0) {
        C0(i, 0, 0);
      } else {
        C(i, 0, 1);
      }
    }
    cout << ans << '\n';
  }
  return 0;
}