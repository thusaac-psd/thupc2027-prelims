#include <bits/stdc++.h>
typedef long long ll;
using std::min; using std::max;
#define rd() read<ll>()
#define lowbit(x) -x & x
#define E(i, l, r) for (ll i = l; i <= r; ++ i)
template <typename T> inline T read() {
  T x = 0; bool f = 0; char c = getchar();
  while (c < '0' || c > '9') {if (c == '-') f = 1; c = getchar();}
  while (c >= '0' & c <= '9') x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
  return f ? -x : x;
}
template <typename T> void write(T x) {
  if (x < 0) putchar('-'), x = -x;
  if (x / 10) write(x / 10); putchar((x % 10) ^ 48);
}
namespace pigeon {
  ll x1, y1, x2, y2, x3, y3;
  ll u1, v1, u2, v2, u3, v3;
  ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) return x = 1, y = 0, a;
    ll d = exgcd(b, a % b, y, x);
    y -= a / b * x; return d;
  }
  bool get(ll a, ll b, ll c) {
    // std::cout << a << ' ' << b << ' ' << c << '\n';
    // a = llabs(a); b = llabs(b); c = llabs(c);
    ll x, y; ll d = exgcd(a, b, x, y);
    if (c % d) return 0;
    x = x * c / d, y = y * c / d;
    ll dx = b / d, dy = a / d;
    ll t1 = llabs(x - y), t2 = llabs(dx + dy);
    // std::cout << x << ' ' << y << ' ' << dx << ' ' << dy << '\n';
    if (t1 % 3 == 0) return 1;
    else if (t2 % 3 != 0) return 1;
    return 0;
  }
  bool check() {
    ll dx = x1 - u1, dy = y1 - v1;
    if (dx != x2 - u2 || dy != y2 - v2) return 0;
    if (dx != x3 - u3 || dy != y3 - v3) return 0;
    ll dx1 = x1 - x2, dx2 = x1 - x3;
    ll dy1 = y1 - y2, dy2 = y1 - y3;
    ll a = dx1 - dy1, b = dx2 - dy2, t = dx - dy;
    return get(a, b, t) && get(dy1, dy2, dy);
  }
  void tran1() {
    x1 = x2 + x3 - x1; y1 = y2 + y3 - y1;
  }
  void tran2() {
    x2 = x1 + x3 - x2; y2 = y1 + y3 - y2;
  }
  void tran3() {
    x3 = x1 + x2 - x3; y3 = y1 + y2 - y3;
  }
  void Main() {
    x1 = rd(); y1 = rd();
    x2 = rd(); y2 = rd();
    x3 = rd(); y3 = rd();
    u1 = rd(); v1 = rd();
    u2 = rd(); v2 = rd();
    u3 = rd(); v3 = rd();
    if (check()) {printf("Yes\n"); return;}

    tran1();
    if (check()) {printf("Yes\n"); return;}

    tran2();
    if (check()) {printf("Yes\n"); return;}

    tran3();
    if (check()) {printf("Yes\n"); return;}

    tran1();
    if (check()) {printf("Yes\n"); return;}

    tran2();
    if (check()) {printf("Yes\n"); return;}
    printf("No\n");
  }
}
int main() {
  int T = rd();
  while (T --) pigeon::Main();
  return 0;
}