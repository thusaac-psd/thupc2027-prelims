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
  const int N = 2e5 + 5;
  const int m1 = 66, m2 = 41;
  struct Node {
    ll x, y, k, t;
    Node() {x = y = k = t = 0;}
    Node(ll _x, ll _y, ll _k, ll _t) : x(_x), y(_y), k(_k), t(_t) {}
    friend bool operator < (Node a, Node b) {
      if (a.x != b.x) return a.x < b.x;
      return a.y < b.y;
    }
  };
  int n;
  std::vector<Node> res;
  ll a[m1][m2], b[N], c[m1][m2];
  std::vector<int> E[m1][m2];
  void Main() {
    n = rd();
    res.clear();
    E(i, 0, m1 - 1)
      E(j, 0, m2 - 1)
        a[i][j] = c[i][j] = 0, E[i][j].clear();
    E(i, 1, n) b[i] = rd();
    ll d = b[1], sum = 0;
    E(i, 2, n) d = std::__gcd(d, b[i]);
    E(i, 1, n) sum += b[i] / d;
    int cl2 = 0, cl3 = 0;
    while (sum % 3 == 0) sum /= 3, ++ cl3;
    while (sum % 2 == 0) sum /= 2, ++ cl2;
    if (sum != 1) {
      printf("No\n");
      return;
    } a[cl2][cl3] = 1;
    E(i, 1, n) {
      int c2 = 0, c3 = 0; b[i] /= d;
      while (b[i] % 2 == 0) ++ c2, b[i] /= 2;
      while (b[i] % 3 == 0) ++ c3, b[i] /= 3;
      if (b[i] != 1) {
        printf("No\n");
        return;
      }
      if (c2 > cl2 || c3 > cl3) {
        printf("No\n");
        return;
      }
      ++ c[c2][c3];
      E[c2][c3].push_back(i);
    }
    for (int i = cl2, j = cl3; ~i && ~j; -- i, -- j) {
      a[i + 1][j] += a[i + 1][j + 1] * 3;
      res.push_back(Node(i + 1, j, 3, a[i + 1][j + 1]));
      E(k, 0, j) {
        a[i][k] += a[i + 1][k] * 2;
        res.push_back(Node(i, k, 2, a[i + 1][k]));
      }
      E(k, 0, i) {
        a[k][j] += a[k][j + 1] * 3;
        res.push_back(Node(k, j, 3, a[k][j + 1]));
      }
      E(k, 0, j - 1) {
        if (c[i][k] > a[i][k]) {
          ll del = c[i][k] - a[i][k];
          if (del % 3 == 0) del /= 3;
          else del = del / 3 + 1;
          c[i][k + 1] += del; a[i][k] += 3 * del;
          res.push_back(Node(i, k, 3, del));
        }
        a[i][k] -= c[i][k];
      }
      E(k, 0, i - 1) {
        if (c[k][j] > a[k][j]) {
          ll del = c[k][j] - a[k][j];
          if (del % 2 == 0) del /= 2;
          else del = del / 2 + 1;
          c[k + 1][j] += del; a[k][j] += 2 * del;
          res.push_back(Node(k, j, 2, del));
        }
        a[k][j] -= c[k][j];
      }
      if (c[i][j] > a[i][j]) {
        printf("No\n");
        return;
      } a[i][j] -= c[i][j];
    } printf("Yes\n");
    std::sort(res.begin(), res.end());
    ll ans = 0;
    for (auto [x, y, k, t] : res) ans += t;
    write(ans); puts("");
    for (auto [x, y, k, t] : res) {
      while (t --) {
        printf("%lld ", k);
        ll minx = 1e9;
        E(i, 1, k) {
          ll t = E[x][y].back();
          E[x][y].pop_back(); minx = min(minx, t);
          printf("%lld ", t);
        } puts("");
        if (k == 2) E[x + 1][y].push_back(minx);
        else E[x][y + 1].push_back(minx);
      }
    }
  }
}
int main() {
  int T = rd();
  while (T --) pigeon::Main();
  return 0;
}