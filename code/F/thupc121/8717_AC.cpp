#include <ctime>
#include <iostream>
#include <vector>
#define LL long long

using namespace std;

const int kMaxN = 2e5 + 1, kMaxM2 = 65, kMaxM3 = 43;
struct V {
  int c, x, y, z;
};
int t, n, m2, m3;
vector<int> a[kMaxM2][kMaxM3];
vector<V> ans;

LL Gcd(LL x, LL y) { return y ? Gcd(y, x % y) : x; }

bool Init() {
  static LL o[kMaxN];
  LL g = 0, s = 0;
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> o[i], g = Gcd(g, o[i]), s += o[i];
  }
  s /= g, m2 = m3 = 0;
  for (; s % 2 == 0; s /= 2) {
    m2++;
  }
  for (; s % 3 == 0; s /= 3) {
    m3++;
  }
  if (s != 1) {
    return 0;
  }
  for (int i = 0; i <= m2; i++) {
    for (int j = 0; j <= m3; j++) {
      a[i][j].clear();
    }
  }
  for (int i = 1; i <= n; i++) {
    int c2 = 0, c3 = 0;
    LL x = o[i] / g;
    for (; x % 2 == 0; x /= 2) {
      c2++;
    }
    for (; x % 3 == 0; x /= 3) {
      c3++;
    }
    if (x != 1) {
      return 0;
    }
    a[c2][c3].push_back(i);
  }
  return 1;
}

bool Pow(LL s) {
  if (s == 0) {
    return 0;
  }
  for (; s % 3 == 0; s /= 3) {
  }
  return s == 1;
}

bool Calc() {
  ans.clear();
  for (int i = 0; i < m2; i++) {
    LL s = 0;
    for (int j = m3; j >= 0; j--) {
      s = s * 3 + a[i][j].size();
    }
    LL w = 0;
    static LL g[kMaxM3];
    fill(&g[0], &g[m3] + 1, 0);
    for (int j = m3; j >= 0; j--) {
      g[j] = min(w, (LL)a[i][j].size()), w -= g[j];
      if (!w) {
        w = (a[i][j].size() - g[j]) & 1;
      }
      w *= 3;
    }
    if (w) {
      return 0;
    }
    for (int j = 0; j <= m3; j++) {
      w = (w + g[j]) / 3;
      for (int k = w; k; k--) {
        static int x, y, z;
        x = a[i][j].back(), a[i][j].pop_back();
        y = a[i][j].back(), a[i][j].pop_back();
        z = a[i][j].back(), a[i][j].pop_back();
        x > y ? swap(x, y) : void();
        y > z ? swap(y, z) : void();
        x > y ? swap(x, y) : void();
        ans.push_back({3, x, y, z});
        a[i][j + 1].push_back(x);
      }
      for (int k = a[i][j].size() / 2; k; k--) {
        static int x, y;
        x = a[i][j].back(), a[i][j].pop_back();
        y = a[i][j].back(), a[i][j].pop_back();
        x > y ? swap(x, y) : void();
        ans.push_back({2, x, y, 0});
        a[i + 1][j].push_back(x);
      }
    }
  }
  for (int j = 0; j < m3; j++) {
    while (a[m2][j].size() >= 3) {
      static int x, y, z;
      x = a[m2][j].back(), a[m2][j].pop_back();
      y = a[m2][j].back(), a[m2][j].pop_back();
      z = a[m2][j].back(), a[m2][j].pop_back();
      x > y ? swap(x, y) : void();
      y > z ? swap(y, z) : void();
      x > y ? swap(x, y) : void();
      ans.push_back({3, x, y, z});
      a[m2][j + 1].push_back(x);
    }
  }
  return 1;
}

int main() {
  // freopen("test.in", "r", stdin);
  // freopen("test.out", "w", stdout);
  cin.tie(0), cout.tie(0);
  ios::sync_with_stdio(0);
  cin >> t;
  while (t--) {
    if (Init() && Calc()) {
      cout << "Yes\n";
      cout << ans.size() << '\n';
      for (V i : ans) {
        cout << i.c << ' ';
        if (i.c == 2) {
          cout << i.x << ' ' << i.y << '\n';
        } else {
          cout << i.x << ' ' << i.y << ' ' << i.z << '\n';
        }
      }
    } else {
      cout << "No\n";
    }
  }
  // cout << clock() << '\n';
  return 0;
}
