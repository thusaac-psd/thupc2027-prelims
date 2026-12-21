#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Node {
  ll x, y;
};
Node operator-(const Node &a, const Node &b) {
  return {a.x - b.x, a.y - b.y};
}
bool operator==(const Node &a, const Node &b) {
  return a.x == b.x && a.y == b.y;
}
Node neg(Node a) {
  return {-a.x, -a.y};
}
ll cross(Node a, Node b) {
  return a.x * b.y - a.y * b.x;
}
bool chk(Node a) {
  if (abs(a.x) == 1 && a.y == 0) return 1;
  if (abs(a.x) == 1 && a.x + a.y == 0) return 1;
  if (a.x == 0 && abs(a.y) == 1) return 1;
  return 0;
}
void solve() {
  Node p[3], q[3], r[3];
  cin >> p[0].x >> p[0].y >> p[1].x >> p[1].y >> p[2].x >> p[2].y;
  cin >> q[0].x >> q[0].y >> q[1].x >> q[1].y >> q[2].x >> q[2].y;
  Node u = p[1] - p[0], v = p[2] - p[0];
  ll val = cross(u, v);
  for (int i = 0; i < 3; ++i) {
    Node t = q[i] - p[0];
    ll tx = cross(t, v), ty = cross(u, t);
    if (tx % val || ty % val) {
      cout << "No\n";
      return;
    }
    r[i] = {tx / val, ty / val};
    if (((r[i].x - r[i].y) % 3 + 3) % 3 != i) {
      cout << "No\n";
      return;
    }
  }
  if (chk(r[1] - r[0]) && chk(r[2] - r[0]) && chk(r[2] - r[1])) {
    cout << "Yes\n";
  } else {
    cout << "No\n";
  }
}
int main() {
  freopen("in.x", "r", stdin);
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  cin >> T;
  // base
  // +-1
  while (T--)
    solve();
  return 0;
}