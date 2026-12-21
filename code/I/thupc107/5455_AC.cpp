#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

int main() {
  cin.tie(0)->sync_with_stdio(0);
  int tt = 1;
  cin >> tt;
  for (; tt--;) {
    pair<int, int> sp[3], tp[3];
    for (auto& [x, y] : sp) {
      cin >> x >> y;
    }
    for (auto& [x, y] : tp) {
      cin >> x >> y;
    }
    pair<ll, ll> ds[3], dt[3];
    for (int i = 0; i < 3; ++i) {
      ds[i].first = sp[i].first - sp[(i + 1) % 3].first;
      ds[i].second = sp[i].second - sp[(i + 1) % 3].second;
      dt[i].first = tp[i].first - tp[(i + 1) % 3].first;
      dt[i].second = tp[i].second - tp[(i + 1) % 3].second;
    }
    sort(ds, ds + 3);
    sort(dt, dt + 3);
    if (ds[0] != dt[0] || ds[1] != dt[1] || ds[2] != dt[2]) {
      cout << "No\n";
      continue;
    }
    /*

ax+by=c
dx+ey=f

ax+ea/d*y=fa/d
x=(ce-fb)/(ae-bd)
y=(cd-fa)/(bd-ea)
    */
    auto chk = [](ll a, ll b, ll c, ll d, ll e, ll f) -> bool {
      ll k = a * e - b * d;
      if (k == 0) {
        return (a * f == c * d && c % __gcd(a, b) == 0);
      }
      return (c * e - f * b) % k == 0 && (c * d - f * a) % k == 0;
    };
    bool ans = chk(ds[1].first - ds[0].first, ds[2].first - ds[0].first, sp[0].first - tp[0].first, ds[1].second - ds[0].second, ds[2].second - ds[0].second, sp[0].second - tp[0].second);
    cout << (ans ? "Yes" : "No") << '\n';
  }
  return 0;
}
/*
p1 p2 p3
p1 p2 p1+p2-p3

p1'-p2'=p1-p2
p2'-p3'=p3-p1
p3'-p1'=p2-p3

(1,2,3)->(1,3,2)
(1,2,3)->(2,1,3)
(1,2,3)->(3,2,1)

1 2 3
1 3 2 3
3 1 2 2
3 2 1 3
1 2 3 1

p2+p3-p1 = p1-d1+d3

x+y+z=0
x*d1+y*d2+z*d3=p1-p1'

d1=(-1,0)
d2=(1,-1)
d3=(0,1)

x+y+z=0
-x+y=-1
-y+z=0
2y+z=-1

ax+by=c
dx+ey=f

ax+ea/d*y=fa/d
x=(ce-fb)/(ae-bd)
y=(cd-fa)/(bd-ea)
*/