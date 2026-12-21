#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

struct Vec {
  i64 x, y;

  Vec() : x(0), y(0) {}
  Vec(i64 x, i64 y) : x(x), y(y) {}

  bool operator<(const Vec &p) const { return std::tie(x, y) < std::tie(p.x, p.y); }
  bool operator==(const Vec &p) const { return x == p.x && y == p.y; }

  Vec operator-() const { return {-x, -y}; }
  Vec operator+(const Vec &p) const { return {x + p.x, y + p.y}; }
  Vec operator-(const Vec &p) const { return {x - p.x, y - p.y}; }
  Vec operator*(i64 k) const { return {x * k, y * k}; }
  Vec operator/(i64 k) const { return {x / k, y / k}; }

  i64 det(const Vec &p) const { return x * p.y - y * p.x; }
  i64 dot(const Vec &p) const { return x * p.x + y * p.y; }
  i64 norm2() const { return x * x + y * y; }
  Vec perp() const { return {-y, x}; }

  int pos() const { return y < 0 ? -1 : (y == 0 && x >= 0 ? 0 : 1); }
};

std::istream &operator>>(std::istream &in, Vec &p) { return in >> p.x >> p.y; }

void solve() {
  Vec p1, p2, p3;
  Vec q1, q2, q3;
  std::cin >> p1 >> p2 >> p3;
  std::cin >> q1 >> q2 >> q3;

  p2 = p2 - p1;
  p3 = p3 - p1;
  q1 = q1 - p1;
  q2 = q2 - p1;
  q3 = q3 - p1;
  p1 = p1 - p1;

  auto to_base = [&](Vec v) -> std::pair<bool, Vec> {
    i64 det = p2.det(p3);
    i64 lambda = v.det(p3);
    i64 mu = p2.det(v);
    if (det < 0) {
      det = -det;
      lambda = -lambda;
      mu = -mu;
    }
    if (mu % det != 0 || lambda % det != 0) return {false, {}};
    return {true, {lambda / det, mu / det}};
  };

  auto [f1, v1] = to_base(q1);
  auto [f2, v2] = to_base(q2);
  auto [f3, v3] = to_base(q3);

  if (!f1 || !f2 || !f3) {
    std::cout << "No" << std::endl;
    return ;
  }

  assert(p2 * v1.x + p3 * v1.y == q1);
  assert(p2 * v2.x + p3 * v2.y == q2);
  assert(p2 * v3.x + p3 * v3.y == q3);

  if (((v1.x - v1.y) % 3 + 3) % 3 != 0 ||
      ((v2.x - v2.y) % 3 + 3) % 3 != 1 || 
      ((v3.x - v3.y) % 3 + 3) % 3 != 2) {
    std::cout << "No" << std::endl;
    return ;
  }

  std::vector<i64> dis{(v1 - v2).norm2(), (v1 - v3).norm2(), (v2 - v3).norm2()};
  std::sort(dis.begin(), dis.end());
  if (dis[0] != 1 || dis[1] != 1 || dis[2] != 2) {
    std::cout << "No" << std::endl;
    return ;
  }

  std::cout << "Yes" << std::endl;
}

int main() {
  int t;
  std::cin >> t;
  while (t--) solve();
}
