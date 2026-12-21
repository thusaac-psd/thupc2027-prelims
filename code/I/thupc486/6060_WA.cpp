#include <bits/stdc++.h>
using ll = long long;

const int maxn = 1e6 + 5;

struct vec {
  ll x, y;
  friend const vec operator+ (const vec &a, const vec &b) { return { a.x + b.x, a.y + b.y }; }
  friend const vec operator- (const vec &a, const vec &b) { return { a.x - b.x, a.y - b.y }; }
  friend const vec operator- (const vec &b) { return { -b.x, -b.y }; }
  friend bool operator== (const vec &a, const vec &b) { return a.x == b.x && a.y == b.y; }
  void swap() { std::swap(x, y); }
} a, b, c, ab, ac, bc, p, q, r, u, v;
std::istream &operator>> (std::istream &a, vec &b) { return a >> b.x >> b.y; }
std::ostream &operator<< (std::ostream &a, const vec &b) { return a << b.x << ' ' << b.y; }

void operate(vec &a, const vec &x, const vec &y) { a = x + y - a; }

ll exgcd(ll a, ll b, ll &x, ll &y) {
  // [SOURCE] rewrote from my old code if it should be from smw
  // [SOURCE] https://www.luogu.com.cn/record/70149697
  if (!b) { return x = 1, y = 0, a; }
  int d = exgcd(b, a % b, x, y);
  int t = x; x = y, y = t - a / b * y;
  return d;
}

bool representable(vec t, vec u, vec v) {
  // std::clog << "check " << t << ' ' << u << ' ' << v << std::endl;
  if (t.x == 0 && t.y == 0) return true;
  if (u.x == 0 && v.x == 0) {
    t.swap(), u.swap(), v.swap();
  }

  // [SOURCE] first half is P5656, method from https://www.luogu.com.cn/article/cwtnrpd1
  ll a0, b0;
  ll d = exgcd(u.x, v.x, a0, b0);
  if (t.x % d) return false;
  ll a1 = a0 * (t.x / d), b1 = b0 * (t.x / d);
  ll dab = std::__gcd(u.x, v.x), da = v.x / dab, db = u.x / dab;
  // a1 + Kda, b1 - Kdb

  ll y0 = a1 * u.y + b1 * v.y;
  ll dy0 = da * u.y - db * v.y;
  // std::clog << "sp sol " << a1 << ' ' << b1 << ' ' << y0 << ' ' << da << ' ' << db << ' ' << dy0 << std::endl;
  return (dy0 && (y0 - t.y) % dy0 == 0) || (!dy0 && y0 == t.y);
}

bool check() {
  return a - b == p - q && a - c == p - r && b - c == q - r && representable(a - p, u, v);
}

void solve() {
  std::cin >> a >> b >> c >> p >> q >> r;
  ab = b - a, ac = c - a, bc = c - b;
  u = ab + ac; v = ab - bc;
  // std::clog << u << ' ' << v << std::endl;

  bool flag = false;
  flag = flag || check();
  operate(c, a, b);
  flag = flag || check();
  operate(a, b, c);
  flag = flag || check();
  operate(c, a, b);
  flag = flag || check();
  operate(a, b, c);
  flag = flag || check();
  operate(c, a, b);
  flag = flag || check();
  operate(a, b, c);

  if (flag) std::cout << "Yes\n";
  else std::cout << "No\n";
}

int main() {
  using namespace std;
  ios::sync_with_stdio(false);
  cin.tie(0); cout.tie(0);

  int T; cin >> T;
  while (T--) solve();

  cout.flush();
  return 0;
}
