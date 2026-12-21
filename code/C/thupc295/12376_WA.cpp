#include<bits/stdc++.h>
#define rep(i,l,r) for (int i = l; i <= r; i ++)
#define rrp(i,l,r) for (int i = l; i >= r; i --)
using namespace std;
typedef long long LL;
const int N = 2e5 + 5;
const LL inf = 1.1e18;

int n, m, q, c[N], t[N];
LL act[N];
struct qrys {
  int i, c, t;
} qr[N];

struct segtree { // 区间+ 单点修 查最大值
  struct node {
    int sum, ans;
    node operator+(const node &x) const {
      return {sum + x.sum, max(ans, sum + x.ans)};
    }
  } t[N << 1];
  int n;
  void init(int _n) { n = _n; }
  void add(int x, LL v) {
    if (x > n) return ;
    t[x += n - 1].sum += v, t[x].ans += v;
    for (; x >>= 1; ) t[x] = t[x << 1] + t[x << 1 | 1];
  }
  void add(int l, int r, LL v) {
    add(l, v), add(r + 1, -v);
  }
  int qry(int l, int r) {
    node p = {0, 0}, q = {0, 0};
    for (l += n - 1, r += n - 1; l <= r; l >>= 1, r >>= 1) {
      if (l & 1) p = p + t[l ++];
      if (~r & 1) q = t[r --] + q;
    }
    return (p + q).ans;
  }
} T;

int posnc[N], posqc[N], revc[N];

void read() {
  cin >> n >> m >> q;
  vector<pair<LL, int>> vec;
  vector<pair<int, int>> vec2;
  const int lim = 2 * (n + 5);
  rep (i, 1, n) {
    LL _c, _t; cin >> _c >> _t;
    if (_t == -1) _t = inf;
    c[i] = min<LL>(_c, lim);
    vec.emplace_back(_t, i);
    vec2.emplace_back(c[i], i);
  }
  rep (i, 1, q) {
    int x; LL c, t; cin >> x >> c >> t;
    if (t == -1) t = inf;
    c = min<LL>(c, lim);
    vec.emplace_back(t, -i), qr[i] = {x, c, 0};
    vec2.emplace_back(c, i);
  }
  sort(vec.begin(), vec.end());
  rep (i, 1, vec.size()) {
    auto [v, x] = vec[i - 1];
    act[i] = v;
    if (x < 0) qr[-x].t = i;
    else t[x] = i;
  }
  sort(vec2.begin(), vec2.end());
  rep (i, 1, vec2.size()) {
    auto [_, x] = vec2[i - 1];
    revc[i] = x;
    if (x < 0) posqc[-x] = i;
    else posnc[x] = i;
  }
  T.init(n + q);
}

void fakemain() {
  read();
}

signed main() {
  cin.tie(0)->ios::sync_with_stdio(0), cout.tie(0);
  int T = 1;
  // cin >> T;
  while (T --) fakemain();
}
// 根本不想写 康神开播了