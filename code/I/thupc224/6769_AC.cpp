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

ll p[6], q[6];
void solve() {
  for(int i = 0; i < 6; i++) cin >> p[i];
  for(int i = 0; i < 6; i++) cin >> q[i];
  for(int i = 2; i < 6; i++) p[i] -= p[i % 2];
  for(int i = 0; i < 6; i++) q[i] -= p[i % 2];
  ll c = -p[3], d = p[2], a = -p[5], b = p[4];
  for(int i = 2; i < 6; i += 2) {
    ll x = p[i], y = p[i + 1];
    ll xx = a * x + b * y, yy = c * x + d * y;
    p[i] = xx, p[i + 1] = yy;
  }
  for(int i = 0; i < 6; i += 2) {
    ll x = q[i], y = q[i + 1];
    ll xx = a * x + b * y, yy = c * x + d * y;
    q[i] = xx, q[i + 1] = yy;
  }
  p[0] = p[1] = 0;
  // cerr << "----------- ??\n";
  // for(int i = 0; i < 6; i++) cerr << p[i] << " "; cerr << endl;
  // for(int i = 0; i < 6; i++) cerr << q[i] << " "; cerr << endl;
  ll x = p[2], y = p[5];
  // assert(x != 0 && y != 0);
  for(int i = 0; i < 6; i += 2) {
    if(q[i] % x) {
      cout << "No\n";
      return;
    }
    q[i] /= x;
  }
  for(int i = 1; i < 6; i += 2) {
    if(q[i] % y) {
      cout << "No\n";
      return;
    }
    q[i] /= y;
  }
  // cerr << "see\n";
  // for(int i = 0; i < 6; i++) cerr << p[i] << " "; cerr << endl;
  // for(int i = 0; i < 6; i++) cerr << q[i] << " "; cerr << endl;
  int cnt = 0;
  cnt += (abs(q[0] - q[2]) + abs(q[1] - q[3]) == 1);
  cnt += (abs(q[0] - q[4]) + abs(q[1] - q[5]) == 1);
  cnt += (abs(q[2] - q[4]) + abs(q[3] - q[5]) == 1);
  if(q[0] == q[2] && q[2] == q[4]) {
    cout << "No\n";
    return;
  }
  if(q[1] == q[3] && q[3] == q[5]) {
    cout << "No\n";
    return;
  }
  if(cnt != 2) {
    cout << "No\n";
    return;
  }
  // cerr << "see\n";
  // for(int i = 0; i < 6; i++) cerr << p[i] << " "; cerr << endl;
  // for(int i = 0; i < 6; i++) cerr << q[i] << " "; cerr << endl;
  if((q[0] - q[1]) % 3 != 0) {
    cout << "No\n";
    return;
  }
  if(((q[2] - q[3]) % 3 + 3) % 3 != 1) {
    cout << "No\n";
    return;
  }
  if(((q[4] - q[5]) % 3 + 3) % 3 != 2) {
    cout << "No\n";
    return;
  }
  cout << "Yes\n";
}

bool Med;
int main() {
  // init_fac();
  // fprintf(stderr, "%.3lf MB\n", (&Mbe - &Med) / 1048576.0);
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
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
g++ i.cpp -o i -std=c++14 -O2 -DALEX_WEI
*/