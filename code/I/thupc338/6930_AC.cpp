#include<bits/stdc++.h>
#define int long long
#define FOR(i, s, t) for(int i = (s); i <= (t); ++i)
#define ROF(i, s, t) for(int i = (s); i >= (t); --i)
#define IL inline
#define pb push_back
#define pii pair<int, int>
#define mkp make_pair
#define fi first
#define se second

using namespace std;

const int N = 1e6 + 5;

int T;
int a[3][2], b[3][2];
int temp[3][2];

IL int getnxt(int x) {
  return (x == 2 ? 0 : x + 1);
}

IL bool chk() {
  int dx = a[1][0] - a[0][0], dy = a[1][1] - a[0][1];
  int pos = -1;
  FOR(i, 0, 2) {
    int nxt = getnxt(i);
    int ddx = b[nxt][0] - b[i][0], ddy = b[nxt][1] - b[i][1];
    if(ddx == dx && ddy == dy) {
      pos = i;
      break;
    }
  }
  if(pos == -1) return false;
  int p1 = pos, p2 = getnxt(pos), p3 = getnxt(p2);
  if((a[1][0] - a[0][0] != b[p2][0] - b[p1][0]) || (a[1][1] - a[0][1] != b[p2][1] - b[p1][1])) return false;
  if((a[2][0] - a[1][0] != b[p3][0] - b[p2][0]) || (a[2][1] - a[1][1] != b[p3][1] - b[p2][1])) return false;
  dx = b[p1][0] - a[0][0], dy = b[p1][1] - a[0][1];
  int x1 = a[1][0] - a[0][0], y1 = a[1][1] - a[0][1];
  int x2 = a[2][0] - a[0][0], y2 = a[2][1] - a[0][1];
  if(x1 * y2 == x2 * y1) return false;
  int det = x1 * y2 - x2 * y1;
  if((dx * y2 - dy * x2) % det != 0) return false;
  int a = -(dy * x2 - dx * y2) / det;
  if((dy * x1 - dx * y1) % det != 0) return false;
  int b = (dy * x1 - dx * y1) / det;
  int tmp = ((a - b) % 3 + 3) % 3;
  if(tmp == pos) return true;
  else return false;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> T;
  while(T--) {
    FOR(i, 0, 2) FOR(j, 0, 1) cin >> a[i][j];
    FOR(i, 0, 2) FOR(j, 0, 1) cin >> b[i][j];
    bool fl = chk();
    a[2][0] = a[0][0] + a[1][0] - a[2][0], a[2][1] = a[0][1] + a[1][1] - a[2][1];
    fl |= chk();
    if(fl) cout << "Yes\n";
    else cout << "No\n";
  }
  return 0;
}
