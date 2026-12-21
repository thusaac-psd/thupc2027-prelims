#include <bits/stdc++.h>
using namespace std;

using point = pair<int64_t, int64_t>;
constexpr int64_t bad_value = numeric_limits<int64_t>::min();
constexpr point bad_point = {bad_value, bad_value};

istream &operator>>(istream &in, point &p) { return in >> p.first >> p.second; }
point operator-(const point &l, const point &r) { return {l.first - r.first, l.second - r.second}; }
point operator-=(point &l, const point &r) { return l.first -= r.first, l.second -= r.second, l; }

int64_t det(int64_t a, int64_t b, int64_t c, int64_t d) { return a * d - b * c; }
int64_t dis(const point &P, const point &Q) { return abs(P.first - Q.first) + abs(P.second - Q.second); }

point solve(int64_t a0, int64_t b0, int64_t c0, int64_t a1, int64_t b1, int64_t c1) {
  int64_t C = det(a0, b0, a1, b1);
  if (C == 0) return bad_point;
  int64_t A = det(c0, b0, c1, b1);
  int64_t B = det(a0, c0, a1, c1);
  if (A % C || B % C) return bad_point;
  return {A / C, B / C};
}

point solve(const point &I, const point &J, const point &P) { return solve(I.first, J.first, P.first, I.second, J.second, P.second); }

bool solve(const string &A, const string &B) {
  array<int, 256> ca{}, cb{};
  for (const char &c : A) ++ca[c];
  for (const char &c : B) ++cb[c];
  for (int i = 'a'; i <= 'z'; ++i) {
    if ((ca[i] - cb[i]) % 2) return false;
  }
  return true;
}

bool solve(point A, point B, point C, point X, point Y, point Z) {
  B -= A, C -= A, X -= A, Y -= A, Z -= A, A -= A;
  X = solve(B, C, X), Y = solve(B, C, Y), Z = solve(B, C, Z);
  if (X == bad_point || Y == bad_point || Z == bad_point) return false;
  auto diff = [](const point &P) { return P.first - P.second; };
  if ((3 + diff(X)) % 3 != 0 || (3 + diff(Y)) % 3 != 1 || (3 + diff(Z)) % 3 != 2) return false;
  array<int64_t, 3> diss;
  diss[0] = dis(X, Y), diss[1] = dis(Y, Z), diss[2] = dis(Z, X);
  sort(diss.begin(), diss.end());
  if (diss[0] != 1 || diss[1] != 1 || diss[2] != 2) return false;
  return true;
}

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    point A, B, C;
    point X, Y, Z;
    cin >> A >> B >> C >> X >> Y >> Z;
    cout << (solve(A, B, C, X, Y, Z) ? "Yes\n" : "No\n");
  }
  return 0;
}