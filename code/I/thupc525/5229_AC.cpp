#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;

#define ALL(x) begin(x), end(x)
#define SZ(x) (int)(x).size()

struct P {
  ll x, y;
};
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
ll Cross(P a, P b) { return a.x * b.y - a.y * b.x; }

using Tri = array<P, 3>;

pair<bool, array<ll, 2>> Check(Tri a, Tri b) {
  for (int i = 1; i <= 2; i++)
    if (!(a[i] - a[0] == b[i] - b[0])) return {};
  ll t = Cross(a[1] - a[0], a[2] - a[0]);
  assert(t);
  array<ll, 2> pos;
  for (int i = 1; i <= 2; i++) {
    ll r = Cross(a[i] - a[0], b[0] - a[0]);
    if (r % t) return {};
    pos[i - 1] = r / t * (i == 1 ? 1 : -1);
  }
  return {true, pos};
}

int Id(ll x, ll y) { return ((y - x) % 3 + 3) % 3; }

void Solve() {
  Tri a, b;
  for (int i = 0; i < 3; i++) cin >> a[i].x >> a[i].y;
  for (int i = 0; i < 3; i++) cin >> b[i].x >> b[i].y;

  // auto [ok, pos] = Check(a, b);
  // cerr << "ok: " << ok << "\n";
  // if (ok) cerr << "pos: " << pos[0] << " " << pos[1] << "\n";
  // return;

  int p[3] = {0, 1, 2};
  do {
    Tri aa;
    for (int i = 0; i < 3; i++) aa[i] = a[p[i]];
    for (int i = 0; i < 2; i++) {
      auto [ok, pos] = Check(aa, b);
      auto [x, y] = pos;
      ok &= p[Id(x, y)] == 0;
      ok &= p[Id(x, y + 1)] == 1;
      ok &= p[Id(x + 1, y)] == 2;
      if (ok) {
        cout << "YES\n";
        return;
      }
      aa[0] = aa[1] + aa[2] - aa[0];
    }
  } while (next_permutation(ALL(p)));
  cout << "NO\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;
  while (T--) Solve();
}