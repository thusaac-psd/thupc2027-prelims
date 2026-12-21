/*******************************
| Author:  Albert_Wei
| Problem: C. 选图
| URL:     https://nflsoi.cc:10999/c/2331/p/3
| When:    08:29:14
| Date:    2026-10-29
*******************************/
#include <bits/stdc++.h>
// #define int long long
#define F(i, l, r) for (int i = l; i <= r; i ++)
#define G(i, r, l) for (int i = r; i >= l; i --)
using namespace std;

#define fi first
#define se second
#define MP make_pair
typedef long long LL;
typedef unsigned long long ull;
typedef pair<LL, int> pli;
typedef pair<int, int> pii;
typedef pair<ull, int> pui;

const int MOD = 1e9 + 7, N = 2007;

template<typename T>
T& Fmin(T &x, T y) { return x = x < y ? x : y; }
template<typename T>
T& Fmax(T &x, T y) { return x = y < x ? x : y; }

LL read() {
  char c = getchar(); LL x = 0, p = 1;
  while ((c < '0' || c > '9') && c != '-') c = getchar();
  if (c == '-') p = -1, c = getchar();
  while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48), c = getchar();
  return x * p;
}

auto fplus = [](int x, int y) { return x + y < MOD ? x + y : x + y - MOD; };
auto fminus = [](int x, int y) { return x < y ? x - y + MOD : x - y; };
auto Fplus = [](int &x, int y) { x = fplus(x, y); };
auto Fminus = [](int &x, int y) { x = fminus(x, y); };
int fpow(int x, int y = MOD - 2) {
  int ans = 1;
  for (; y; x = (LL) x * x % MOD, y >>= 1)
    if (y & 1) ans = (LL) ans * x % MOD;
  return ans;
}

#ifndef ONLINE_JUDGE
namespace __DEBUG_UTIL__ {
  template < typename T > concept is_iterable = requires(T && x) {
    begin(x);
  } && !is_same_v < remove_cvref_t < T > , string > ;
  void print(const char * x) { cerr << x; }
  void print(char x) { cerr << "\'" << x << "\'"; }
  void print(bool x) { cerr << (x ? "T" : "F"); }
  void print(string x) { cerr << "\"" << x << "\""; }
  void print(vector < bool > && v) {
    int f = 0;
    cerr << "{";
    for (auto && i : v) cerr << (f ++ ? ", " : "") << (i ? "T" : "F");
    cerr << "}";
  }
  template < typename T > void print(T && x) {
    if constexpr(is_iterable < T > ) if (size(x) && is_iterable < decltype( * (begin(x))) > ) {
      int f = 0;
      cerr << "\n~~~~~\n";
      for (auto && i : x) cerr << setw(2) << left << f ++, print(i), cerr << "\n";
      cerr << "~~~~~\n";
    } else {
      int f = 0;
      cerr << "{";
      for (auto && i : x) cerr << (f ++ ? ", " : ""), print(i);
      cerr << "}";
    }
    else if constexpr(requires { x.pop(); }) {
      auto temp = x;
      int f = 0;
      cerr << "{";
      if constexpr(requires { x.top(); })
        while (!temp.empty()) cerr << (f ++ ? ", " : ""), print(temp.top()), temp.pop();
      else while (!temp.empty()) cerr << (f ++ ? ", " : ""), print(temp.front()), temp.pop();
      cerr << "}";
    } else if constexpr(requires { x.first; x.second; })
      cerr << '(', print(x.first), cerr << ", ", print(x.second), cerr << ')';
    else if constexpr(requires { get < 0 > (x); }) {
      int f = 0;
      cerr << '(', apply([ & f](auto...args) {
        ((cerr << (f ++ ? ", " : ""), print(args)), ...);
      }, x), cerr << ')';
    } else cerr << x;
  }
  template < typename T, typename...V > void printer(const char * names, T && head, V && ...tail) {
    int i = 0;
    for (size_t bracket = 0; names[i] != '\0' && (names[i] != ',' || bracket != 0); i ++)
      if (names[i] == '(' || names[i] == '<' || names[i] == '{') bracket ++;
      else if (names[i] == ')' || names[i] == '>' || names[i] == '}') bracket --;
    cerr.write(names, i) << " = ", print(head);
    if constexpr(sizeof...(tail)) cerr << " ||", printer(names + i + 1, tail...);
    else cerr << "]\n";
  }
  template < typename T, typename...V > void printerArr(const char * names, T arr[], size_t N, V...tail) {
    size_t i = 0;
    for (; names[i] && names[i] != ','; i ++) cerr << names[i];
    for (i ++; names[i] && names[i] != ','; i ++);
    cerr << " = {";
    for (size_t ind = 0; ind < N; ind ++) cerr << (ind ? ", " : ""), print(arr[ind]);
    cerr << "}";
    if constexpr(sizeof...(tail)) cerr << " ||", printerArr(names + i + 1, tail...);
    else cerr << "]\n";
  }
}
#define debug(...) cerr << '\n' << "DEBUG : [", __DEBUG_UTIL__::printer(#__VA_ARGS__, __VA_ARGS__)
#define debugArr(...) cerr << '\n' << "DEBUG : [", __DEBUG_UTIL__::printerArr(#__VA_ARGS__, __VA_ARGS__)
#else
#define debug(...)
#define debugArr(...)
#endif

vector<int> e[N];
int n, k, a[N], u[N], v[N], p[N], q[N], ans, dis[N][N], fl[N], sk[N], tp, cnt[N], dp[N], inv[N];

void getdis(int x, int rt, int pre) {
  for (int i : e[x]) if (i != pre)
    dis[rt][i] = dis[rt][x] + 1, getdis(i, rt, x);
}
bool check(int x, int y) {
  return abs(a[y] - a[x]) == dis[x][y] - k;
}
int neg(int x) { return x ? MOD - x : 0; }

void dfs(int x, int pre) {
  sk[++ tp] = x;
  if (fl[x] && tp > k / 2) cnt[sk[tp - k / 2 + 1]] ++;
  for (int i : e[x]) if (i != pre) dfs(i, x);
  tp --;
}
void calc(int x, int pre) {
  for (int i : e[x]) if (i != pre) calc(i, x);
  dp[x] = 0;
  if (!k) {
    for (int i : e[x]) if (i != pre) Fplus(dp[x], dp[i]);
    if (fl[x]) dp[x] = fplus(fplus(dp[x], dp[x]), 1);
  } else {
    int mult = 1;
    for (int i : e[x]) if (i != pre) mult = (LL) mult * (cnt[i] + 1) % MOD;
    dp[x] = mult - 1;
    for (int i : e[x]) if (i != pre)
      Fplus(dp[x], (LL) dp[i] * mult % MOD * inv[cnt[i] + 1] % MOD);
  }
}

void solve() {
  n = read(), k = read(), ans = 0, k = -k;
  F(i, 1, n) e[i].clear();
  F(i, 1, n - 1) u[i] = read(), v[i] = read();
  iota(p + 1, p + n + 1, 1);
  F(i, 1, n) a[i] = read();
  sort(p + 1, p + n + 1, [&](int x, int y) {
    return a[x] < a[y];
  });
  sort(a + 1, a + n + 1);
  F(i, 1, n) q[p[i]] = i;
  F(i, 1, n - 1) {
    e[q[u[i]]].push_back(q[v[i]]);
    e[q[v[i]]].push_back(q[u[i]]);
  }
  F(i, 1, n) getdis(i, i, 0);
  if (k < 0 || k % 2 == 1) {
    ans = n;
    F(i, 1, n) F(j, i + 1, n) ans += check(i, j);
    return cout << ans << '\n', void();
  }
  F(i, 1, n) {
    F(j, 1, n) fl[j] = 0, cnt[j] = 0;
    F(j, i + 1, n) fl[j] = check(i, j);
    if (k) dfs(i, 0);
    calc(i, 0), Fplus(ans, dp[i]);
  }
  cout << fplus(ans, n) << '\n';
}

int main() {
  F(i, 1, N - 1) inv[i] = fpow(i);
  int T = read();
  while (T --) solve();
  return 0;
}
