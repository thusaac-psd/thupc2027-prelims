#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int kMaxN = 2e5 + 100;

int t, n, X, Y, x[kMaxN], y[kMaxN];
vector<int> p[65][65];
ll a[kMaxN], s, T[kMaxN];
bool f;
vector<array<int, 4>> ans;

int main() {
  ios::sync_with_stdio(0), cin.tie(0);
  for (cin >> t; t--;) {
    cin >> n, s = X = Y = 0, f = 1;
    for (int i = 1; i <= n; i++) {
      cin >> a[i], s += a[i], x[i] = y[i] = 0;
      for (; a[i] % 2 == 0; x[i]++, a[i] /= 2);
      for (; a[i] % 3 == 0; y[i]++, a[i] /= 3);
      f &= a[i] == a[1];
    }
    for (; s % 2 == 0; X++, s /= 2);
    for (; s % 3 == 0; Y++, s /= 3);
    f &= s == a[1];
    for (int i = 1; i <= n; i++) {
      f &= x[i] <= X && y[i] <= Y;
    }
    if (!f) {
      cout << "NO\n";
      continue;
    }
    for (int i = 1; i <= n; i++) {
      p[x[i]][y[i]].push_back(i);
    }
    int ma = -1;
    for (int i = 0; i <= X; i++) {
      for (int j = 0; j <= Y; j++) {
        p[i][j].size() && (ma = max(ma, j));
      }
      i == X && (ma = Y);
      if (ma < 0) continue;
      fill(T, T + ma + 1, 0);
      T[ma] = i == X ? 1 : 2;
      for (int j = ma; j; j--) {
        max(0ll, int(p[i][j].size()) - T[j]) % 2 == 1 && (T[j - 1] += 3);
        T[j - 1] += max(0ll, T[j] - int(p[i][j].size())) * 3;
        T[j - 1] = min(T[j - 1], n + 1ll);
      }
      if (T[0] > p[i][0].size() || (int(p[i][0].size()) - T[0]) % 2 == 1) {
        f = 0;
        break;
      }
      for (int j = 0; j <= ma; j++) {
        for (int k = 0; k < T[j] / 3; k++) {
          ans.push_back({3, p[i][j][k * 3], p[i][j][k * 3 + 1], p[i][j][k * 3 + 2]});
          j < Y && (p[i][j + 1].push_back(min({p[i][j][k * 3], p[i][j][k * 3 + 1], p[i][j][k * 3 + 2]})), 0);
        }
        for (int k = T[j] / 3 * 3; k + 1 < p[i][j].size(); k += 2) {
          ans.push_back({2, p[i][j][k], p[i][j][k + 1]});
          i < X && (p[i + 1][j].push_back(min(p[i][j][k], p[i][j][k + 1])), 0);
        }
      }
    }
    if (p[X][Y].size() && f) {
      cout << "YES\n"
           << ans.size() << '\n';
      for (auto i : ans) {
        cout << i[0] << ' ' << i[1] << ' ' << i[2] << ' ';
        if (i[0] > 2) {
          cout << i[3];
        }
        cout << '\n';
      }
    } else {
      cout << "NO\n";
    }
    ans.clear();
    for (int i = 0; i <= X; i++) {
      for (int j = 0; j <= Y; j++) {
        p[i][j].clear();
      }
    }
  }
  return 0;
}