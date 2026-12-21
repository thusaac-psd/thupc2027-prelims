#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using LL = __uint128_t;
mt19937 rnd(1064);
int rd(int l, int r) {return rnd() % (r - l + 1) + l;}
LL read() {
  LL x = 0;
  char s = getchar();
  while(!isdigit(s)) s = getchar();
  while(isdigit(s)) x = x * 10 + s - '0', s = getchar();
  return x;
}
void print(LL x) {if(x >= 10) print(x / 10); putchar(x % 10 + '0');}
bool Mbe;

constexpr int mod = 1e9 + 7;
constexpr int N = 1e6 + 5;
constexpr int K = 3e3 + 5;

int ksm(int a, int b) {
  int s = 1;
  while(b) {
    if(b & 1) s = 1ll * s * a % mod;
    a = 1ll * a * a % mod, b >>= 1;
  }
  return s;
}

int fc[N], ifc[N], inv[N];
void init_fac() {
  for(int i = fc[0] = 1; i < N; i++) fc[i] = 1ll * fc[i - 1] * i % mod;
  ifc[N - 1] = ksm(fc[N - 1], mod - 2);
  for(int i = N - 2; ~i; i--) ifc[i] = 1ll * ifc[i + 1] * (i + 1) % mod;
  for(int i = 1; i < N; i++) inv[i] = 1ll * fc[i - 1] * ifc[i] % mod;
}
int bin(int n, int m) {
  if(n < m) return 0;
  return 1ll * fc[n] * ifc[n - m] % mod * ifc[m] % mod;
}

ll n, a[N], d[N], _2[N], _3[N];
vector<int> buc[60][40];
int r[60][40], f[60][40], g[60][40];
void solve() {

  for(int i = 0; i < 60; i++) {
    for(int j = 0; j < 40; j++) {
      buc[i][j].clear();
    }
  }
  memset(r, 0, sizeof(r));
  memset(f, 0, sizeof(f));
  memset(g, 0, sizeof(g));

  cin >> n;
  ll s = 0;
  for(int i = 1; i <= n; i++) {
    cin >> a[i], d[i] = a[i];
    _2[i] = _3[i] = 0;
    while(d[i] % 2 == 0) d[i] /= 2, _2[i]++;
    while(d[i] % 3 == 0) d[i] /= 3, _3[i]++;
    s += a[i] / d[i];
    buc[_2[i]][_3[i]].push_back(i);
  }
  for(int i = 1; i < n; i++) {
    if(d[i] != d[i + 1]) {
      cout << "No\n";
      return;
    }
  }
  ll x = 0, y = 0;
  while(s % 2 == 0) s /= 2, x++;
  while(s % 3 == 0) s /= 3, y++;
  if(s != 1) return cout << "No\n", void();
  r[x][y] = 1;
  ll xx = x, yy = y;
  while(x || y) {
    // cerr << x << " " << y << "\n";
    // for(int i = 0; i <= x; i++) {
    //   for(int j = 0; j <= y; j++) {
    //     cerr << i << " " << j << " " << r[i][j] << "\n";
    //   }
    // }
    while(1) {
      bool done = 0;
      for(int i = 0; i < x; i++) {
        if(r[i][y] < buc[i][y].size()) {
          bool found = 0;
          for(int j = i + 1; j <= x; j++) {
            if(r[j][y] > buc[j][y].size()) {
              for(int k = j - 1; k >= i; k--) {
                r[k + 1][y]--, r[k][y] += 2;
                f[k][y]++;
              }
              found = 1;
              break;
            }
          }
          if(!found) return cout << "No\n", void();
          done = 1;
          break;
        }
      }
      if(!done) break;
    }
    while(1) {
      bool done = 0;
      for(int i = 0; i < y; i++) {
        if(r[x][i] < buc[x][i].size()) {
          bool found = 0;
          for(int j = i + 1; j <= y; j++) {
            if(r[x][j] > buc[x][j].size()) {
              for(int k = j - 1; k >= i; k--) {
                r[x][k + 1]--, r[x][k] += 3;
                g[x][k]++;
              }
              found = 1;
              break;
            }
          }
          if(!found) return cout << "No\n", void();
          done = 1;
          break;
        }
      }
      if(!done) break;
    }
    if(r[x][y] < buc[x][y].size()) return cout << "No\n", void();
    if(x) {
      for(int i = 0; i <= y; i++) {
        int t = r[x][i] - int(buc[x][i].size());
        r[x][i] -= t;
        r[x - 1][i] += t * 2;
        f[x - 1][i] += t;
      }
      x--;
    }
    if(y) {
      for(int i = 0; i <= x; i++) {
        int t = r[i][y] - int(buc[i][y].size());
        r[i][y] -= t;
        r[i][y - 1] += t * 3;
        g[i][y - 1] += t;
      }
      y--;
    }
  }
  for(int i = 1; i <= n; i++) {
    if(r[_2[i]][_3[i]] != buc[_2[i]][_3[i]].size()) {
      cout << "No\n";
      return;
    }
  }
  cout << "Yes\n";
  int ans = 0;
  for(int i = 0; i <= xx; i++) {
    for(int j = 0; j <= yy; j++) {
      ans += f[i][j] + g[i][j];
    }
  }
  cout << ans << "\n";
  for(int i = 0; i <= xx + yy; i++) {
    for(int x = 0; x <= i && x <= xx; x++) {
      int y = i - x;
      if(y > yy) continue;
      while(f[x][y]) {
        f[x][y]--;
        // assert(buc[x][y].size() >= 2);
        cout << 2 << " ";
        int t = n;
        for(int j = 0; j < 2; j++) {
          t = min(t, buc[x][y].back());
          cout << buc[x][y].back() << " ";
          buc[x][y].pop_back();
        }
        cout << "\n";
        buc[x + 1][y].push_back(t);
      }
      while(g[x][y]) {
        g[x][y]--;
        // assert(buc[x][y].size() >= 3);
        cout << 3 << " ";
        int t = n;
        for(int j = 0; j < 3; j++) {
          t = min(t, buc[x][y].back());
          cout << buc[x][y].back() << " ";
          buc[x][y].pop_back();
        }
        cout << "\n";
        buc[x][y + 1].push_back(t);
      }
    }
  }
}

bool Med;
int main() {
  // init_fac();
  // fprintf(stderr, "%.3lf MB\n", (&Mbe - &Med) / 1048576.0);
  // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  #ifdef ALEX_WEI
    freopen("1.in", "r", stdin);
    // freopen("1.out", "w", stdout);
  #endif
  int T = 1;
  cin >> T;
  while(T--) solve();
  // fprintf(stderr, "%.3lf s\n", 1.0 * clock() / CLOCKS_PER_SEC);
  return 0;
}

/*
g++ f.cpp -o f -std=c++14 -O2
*/