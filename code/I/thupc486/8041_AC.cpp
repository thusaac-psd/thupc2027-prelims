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
//	std::cerr << ">>" << u.x << " " << u.y << " " << v.x << " " << v.y << " " << t.x << " " << t.y << "\n";
	if (!u.x && !u.y && !v.x && !v.y && !t.x && !t.y)
		return 1;
	if (!u.y && !v.y && t.y || !u.x && !v.x && t.x){
		return 0;
	}if (1ll * u.x * v.y == 1ll * v.x * u.y){
		if (1ll * u.x * t.y == 1ll * t.x * u.y)
			return u.x ? (t.x % std::gcd(u.x, v.x) == 0) : (t.y % std::gcd(u.y, v.y) == 0);
		else
			return 0;
	}else{
		ll a = u.x, b = v.x, c = t.x, d = u.y, e = v.y, f = t.y;
		ll xz = std::abs(e * c - b * f), xm = std::abs(e * a - b * d);
		ll yz = std::abs(d * c - a * f), ym = std::abs(d * b - e * a); 
		return (xz % xm == 0 && yz % ym == 0);
	}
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
