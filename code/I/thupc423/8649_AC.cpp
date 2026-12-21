#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
int T, m, v[64][5];
inline bool get(int *s) {
   for (int i = 0; i < m; i++) {
      bool f = 1;
      for (int j = 0; j < 5; j++) f &= v[i][j] == s[j];
      if (f) return 1;
   }
   return 0;
}
int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   int st[5] = {1, 0, 0, 1, 0};
   memcpy(v[m++], st, sizeof(st));
   for (int i = 0; i < m; i++) {
      int x1 = v[i][0], y1 = v[i][1], x2 = v[i][2], y2 = v[i][3], f = v[i][4];
      int nt[3][5] = {{-x2, -y2, -x1, -y1, ((f + x1 + x2 - y1 - y2) % 3 + 3) % 3}, {x2 - x1, y2 - y1, x2, y2, f}, {x1, y1, x1 - x2, y1 - y2, f}};
      for (int j = 0; j < 3; j++)
         if (!get(nt[j]))
            memcpy(v[m++], nt[j], sizeof(nt[j]));
   }
   cin >> T;
   while (T--) {
      ll x[3], y[3], u[3], w[3];
      for (int i = 0; i < 3; i++) cin >> x[i] >> y[i];
      for (int i = 0; i < 3; i++) cin >> u[i] >> w[i];
      ll ax = x[1] - x[0], ay = y[1] - y[0], bx = x[2] - x[0], by = y[2] - y[0], dx = u[0] - x[0], dy = w[0] - y[0];
      i128 d = (i128)ax * by - (i128)ay * bx, nx = (i128)dx * by - (i128)dy * bx, ny = (i128)ax * dy - (i128)ay * dx;
      if (nx % d || ny % d) {
         cout << "No\n";
         continue;
      }
      ll cx = nx / d, cy = ny / d;
      int f = (((cx - cy) % 3 + 3) % 3);
      bool ok = 0;
      for (int i = 0; i < m; i++) {
         if (v[i][4] ^ f) continue;
         ll ex = v[i][0] * ax + v[i][1] * bx, ey = v[i][0] * ay + v[i][1] * by;
         ll fx = v[i][2] * ax + v[i][3] * bx, fy = v[i][2] * ay + v[i][3] * by;
         if (u[1] - u[0] == ex && w[1] - w[0] == ey && u[2] - u[0] == fx && w[2] - w[0] == fy) {
            ok = 1;
            break;
         }
      }
      cout << (ok ? "Yes\n" : "No\n");
   }
   return 0;
}