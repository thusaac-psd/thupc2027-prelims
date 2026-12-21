#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
using i128 = __int128_t;
const double eps = 1e-6;

struct vec {
  double x, y;
  vec(double x = 0, double y = 0) : x(x), y(y) {}

  vec operator + (const vec &p) const { return vec(x + p.x, y + p.y); }
  vec operator - (const vec &p) const { return vec(x - p.x, y - p.y); }
  vec operator * (double k) const { return vec(x * k, y * k); }
  vec operator / (double k) const { return vec(x / k, y / k); }

  double dot(const vec &p) const { return x * p.x + y * p.y; }
  i128 cross(const vec &p) const { return (i128)x * (i128)p.y - (i128)y * (i128)p.x; }
  double len() const { return hypot(x, y); }
  double len2() const { return x * x + y * y; }
  double dist(const vec &p) const { return (*this - p).len(); }
  double arg() const { return atan2(y, x); }

  vec rotate(double rad) const {
    return vec(x * cos(rad) + y * sin(rad),
      -x * sin(rad) + y * cos(rad));
  }


  bool operator < (const vec &p) const {
    if (fabs(x - p.x) > eps) return x < p.x;
    if (fabs(y - p.y) > eps) return y < p.y;
    return false;
  }

  bool operator == (const vec &p) const {
    return fabs(x - p.x) < eps && fabs(y - p.y) < eps;
  }

  bool operator != (const vec &p) const {
    return !(*this == p);
  }
};

void solve() {
  array<vec, 3> p, q;
  for (auto &[x, y] : p) cin >> x >> y;
  for (auto &[x, y] : q) cin >> x >> y;

  auto abs = [&](i128 val) {
    return val >= 0 ? val : -val;
  };

  vec v1 = p[1] - p[0], v2 = p[2] - p[0];
  i128 det = v1.cross(v2);
  array<i128, 3> a, b;
  for (int i = 0; auto cur : q) {
    vec d = cur - p[0];
    i128 A = d.cross(v2), B = v1.cross(d);
    if (A % det || B % det) return cout << "No" << endl, void();
    a[i] = A / det, b[i] = B / det;
    int col = ((a[i] + 2 * b[i]) % 3 + 3) % 3;
    if (col != i++) return cout << "No" << endl, void();
  }

  for (int i = 0; i < 3; i++) for (int j = i + 1; j < 3; j++) {
    int dx = a[j] - a[i], dy = b[j] - b[i];
    if (abs(dx) > 1 || abs(dy) > 1 || (dx == 0 && dy == 0)) return cout << "No" << endl, void();
    if (abs(dx) == 1 && abs(dy) == 1 && dx * dy > 0) return cout << "No" << endl, void();
  }

  cout << "Yes" << endl;
  return ;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0);
  int T; cin >> T; while (T--) solve();
  return 0;
}