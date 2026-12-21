#include <iostream>
#include <vector>
#define LL long long

using namespace std;

const int kMaxN = 2e5 + 1, kMaxM2 = 60, kMaxM3 = 38;
struct V {
  int c, x, y, z;
};
int t, n;
vector<int> a[kMaxM2][kMaxM3];
vector<V> ans;

bool Init() {
  for (int i = 0; i < kMaxM2; i++) {
    for (int j = 0; j < kMaxM3; j++) {
      a[i][j].clear();
    }
  }
  LL p = 0;
  cin >> n;
  for (int i = 1; i <= n; i++) {
    static LL x;
    cin >> x;
    int c2 = 0, c3 = 0;
    for (; x % 2 == 0; x /= 2) {
      c2++;
    }
    for (; x % 3 == 0; x /= 3) {
      c3++;
    }
    if (p != 0 && p != x) {
      return 0;
    }
    p = x, a[c2][c3].push_back(i);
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
  int m = 0;
  for (int i = 0; i < kMaxM2; i++) {
    for (int j = 0; j < kMaxM3; j++) {
      if (!a[i][j].empty()) {
        m = max(m, i);
      }
    }
  }
  for (int i = 0; i < kMaxM2; i++) {
    LL s = 0;
    for (int j = kMaxM3 - 1; j >= 0; j--) {
      s = s * 3 + a[i][j].size();
    }
    if (i >= m && Pow(s)) {
      for (int j = 0; j < kMaxM3; j++) {
        while (a[i][j].size() >= 3) {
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
      }
      return 1;
    }
    LL w = 0;
    static LL g[kMaxM3];
    fill(&g[0], &g[kMaxM3], 0);
    for (int j = kMaxM3 - 1; j >= 0; j--) {
      g[j] = min(w, (LL)a[i][j].size()), w -= g[j];
      if (!w) {
        w = (a[i][j].size() - g[j]) & 1;
      }
      w *= 3;
    }
    if (w) {
      return 0;
    }
    for (int j = 0; j < kMaxM3; j++) {
      w = (w + g[j]) / 3;
      for (int k = w; k; k--) {
        static int x, y, z;
        if (a[i][j].size() < 3) {
          exit(-1);
        }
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
        if (a[i][j].size() < 2) {
          exit(-1);
        }
        x = a[i][j].back(), a[i][j].pop_back();
        y = a[i][j].back(), a[i][j].pop_back();
        x > y ? swap(x, y) : void();
        ans.push_back({2, x, y, 0});
        a[i + 1][j].push_back(x);
      }
    }
  }
  return 1;
}

int main() {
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
  return 0;
}
