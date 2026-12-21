#include <bits/stdc++.h>

using std::cin;
using std::cout;

using ll = long long;

struct Point {
  void I() { cin >> x >> y; }

  ll norm2() const { return x * x + y * y; }
  ll dm3() const { return ((x - y) % 3 + 3) % 3; }

  ll x, y;
};

Point operator-(const Point& l, const Point& r) {
  return {l.x - r.x, l.y - r.y};
}

ll operator*(const Point& l, const Point& r) { return l.x * r.y - l.y * r.x; }

int T;
ll mxy;
Point p[3], q[3], ex, ey;

bool trf(Point& u) {
  u = u - p[0];
  ll dx = u * ey, dy = ex * u;
  if (dx % mxy || dy % mxy) return false;
  u = {dx / mxy, dy / mxy};
  return true;
}

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  for (cin >> T; T--;) {
    for (int c = 0; c < 3; ++c) p[c].I();
    for (int c = 0; c < 3; ++c) q[c].I();
    ex = p[1] - p[0];
    ey = p[2] - p[0];
    mxy = ex * ey;
    bool fl = true;
    for (int c = 0; c <= 2; ++c) {
      if (!trf(q[c]) || q[c].dm3() != c) {
        fl = false;
        break;
      }
    }
    cout << (fl ? "Yes" : "No") << '\n';
  }
}