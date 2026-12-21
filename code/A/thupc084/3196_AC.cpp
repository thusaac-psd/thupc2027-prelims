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

const int MOD = 998244353, N = 1e4 + 7;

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

int cnt[26];
string A, B;

void solve() {
  cin >> A >> B;
  memset(cnt, 0, sizeof(cnt));
  for (char c : A) cnt[c - 'a'] ^= 1;
  for (char c : B) cnt[c - 'a'] ^= 1;
  F(i, 0, 25) if (cnt[i]) return cout << 0, void();
  cout << 1;
}

int main() {
  ios::sync_with_stdio(0);
  int T;
  cin >> T;
  while (T --) solve();
  return 0;
}
