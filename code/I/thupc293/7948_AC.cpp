#include <bits/stdc++.h>
using ll = long long;
using i128 = __int128_t;
inline i128 abs(i128 x) {
  return x >= 0 ? x : -x;
}
inline void solve(int tt) {
  int p[3][2], q[3][2];
  for (int i = 0; i < 3; i++)
    for (int j : {0, 1})
      scanf("%d", &p[i][j]);
  for (int i = 0; i < 3; i++)
    for (int j : {0, 1})
      scanf("%d", &q[i][j]);
  i128 a[3][2];
  for (int i = 0; i < 3; i++) {
    // (1 - x - y) * p[0][j] + x * p[1][j] + y * p[2][j] = q[i][j]
    // x * (p[1][j] - p[0][j]) + y * (p[2][j] - p[0][j]) = q[i][j] - p[0][j]
    i128 v00 = p[1][0] - p[0][0], v01 = p[2][0] - p[0][0], v02 = q[i][0] - p[0][0];
    i128 v10 = p[1][1] - p[0][1], v11 = p[2][1] - p[0][1], v12 = q[i][1] - p[0][1];
    // fprintf(stderr, "%d %d %d\n%d %d %d\n", (int)v00, (int)v01, (int)v02, (int)v10, (int)v11, (int)v12);
    if (! v10) std::swap(v00, v10), std::swap(v01, v11), std::swap(v02, v12);
    if (v00 && v10) {
      i128 v0 = v00, v1 = v10;
      v00 *= v1, v01 *= v1, v02 *= v1;
      v10 *= v0, v11 *= v0, v12 *= v0;
      v00 -= v10, v01 -= v11, v02 -= v12;
    }
    // fprintf(stderr, "%d %d %d\n%d %d %d\n", (int)v00, (int)v01, (int)v02, (int)v10, (int)v11, (int)v12);
    if (v02 % v01) return puts("No"), void();
    a[i][1] = v02 / v01;
    v12 -= v11 * a[i][1];
    if (v12 % v10) return puts("No"), void();
    a[i][0] = v12 / v10;
    // fprintf(stderr, "%d %d\n", (int)a[i][0], a[i][1]);
  }
  if (((a[0][1] - a[0][0]) % 3 + 3) % 3 != 0) return puts("No"), void();
  if (((a[1][1] - a[1][0]) % 3 + 3) % 3 != 2) return puts("No"), void();
  if (((a[2][1] - a[2][0]) % 3 + 3) % 3 != 1) return puts("No"), void();
  for (int i = 0; i < 3; i++) {
    bool chk = true;
    for (int j = 0; j < 3; j++)
      if (i != j)
        chk &= abs(a[i][0] - a[j][0]) + abs(a[i][1] - a[j][1]) == 1;
    if (chk) {
      bool flag[2] = {};
      for (int j = 0; j < 3; j++)
        if (i != j)
          flag[a[i][1] != a[j][1]] = true;
      if (flag[0] && flag[1])
        return puts("Yes"), void();
    }
  }
  puts("No");
}
int main() {
  int tn; scanf("%d", &tn);
  for (int tt = 1; tt <= tn; tt++)
    solve(tt);
  return 0;
}