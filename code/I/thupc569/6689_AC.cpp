#include <bits/stdc++.h>
#define int long long

using namespace std;
using Pii = pair<int, int>;

const int N = 1e6 + 5;

struct P {
  int x, y;
} p[3], q[3];

int t;

int C() {
  P u = {p[1].x - p[0].x + p[2].x - p[0].x, p[1].y - p[0].y + p[2].y - p[0].y}, v = {p[2].x - p[1].x + p[0].x - p[1].x, p[2].y - p[1].y + p[0].y - p[1].y};
  for (int i = 1; i < 3; i++) {
    if (q[i].x - p[i].x != q[0].x - p[0].x) {
      return 0;
    }
    if (q[i].y - p[i].y != q[0].y - p[0].y) {
      return 0;
    }
  }
  int c1 = q[0].x - p[0].x, c2 = q[0].y - p[0].y;
  if (!(u.y * v.x - u.x * v.y) && !(c1 * u.y - c2 * u.x) && !(c1 * v.y - c2 * v.x) || (u.y * v.x - u.x * v.y) && (c1 * u.y - c2 * u.x) % (u.y * v.x - u.x * v.y) == 0 && (c1 * v.y - c2 * v.x) % (u.y * v.x - u.x * v.y) == 0) {

    return 1;
  }
  return 0;
}

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0);
  for (cin >> t; t--;) {
    cin >> p[0].x >> p[0].y >> p[1].x >> p[1].y >> p[2].x >> p[2].y;
    cin >> q[0].x >> q[0].y >> q[1].x >> q[1].y >> q[2].x >> q[2].y;
    for (int i = 0; i < 6; i++) {
      if (C()) {
        cout << "Yes\n";
        break;
      }
      p[i % 2].x = p[(i % 2 + 1) % 3].x + p[(i % 2 + 2) % 3].x - p[i % 2].x;
      p[i % 2].y = p[(i % 2 + 1) % 3].y + p[(i % 2 + 2) % 3].y - p[i % 2].y;
      if (i == 5) {
        cout << "No\n";
      }
    }
  }
  return 0;
}
/*
 */