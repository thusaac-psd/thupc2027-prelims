#include <bits/stdc++.h>
#define int long long
#define uint unsigned int
#define pii pair <int, int>
#define pb emplace_back
#define root 1, 1, n
#define id(x) (((x) + B - 1) / B)
#define R(x) (min((x) * B, n))
#define L(x) (((x) - 1) * B + 1)
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
#define ld(x) (lower_bound(disc.begin(), disc.end(), x) - disc.begin())
using namespace std;
const int N = 2e6 + 5, K = 31;
#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
using std::string;
#pragma GCC optimize(2, 3, "Ofast")
#define rep(i, j, k) for (int i = (j), _##i = k; i <= (_##i); ++i)
#define per(i, j, k) for (int i = (j), _##i = k; i >= (_##i); --i)
 
template<typename... Args>
void debug_print(const std::vector<std::string> &tokens) {}
template<typename T, typename... Args>
void debug_print(const std::vector<std::string> &tokens, T x, Args... args) {
    std::cerr << tokens[tokens.size() - 1 - sizeof...(args)] << ": " << x << std::endl;
    debug_print(tokens, args...);
}
 
#define debug(...) \
    do { \
        std::istringstream iss(#__VA_ARGS__); \
        std::vector<std::string> tokens; \
        std::string token; \
        while (std::getline(iss, token, ',')) { \
            token.erase(0, token.find_first_not_of(" ")); \
            token.erase(token.find_last_not_of(" ") + 1); \
            tokens.push_back(token); \
        } \
        debug_print(tokens, __VA_ARGS__); \
    } while(false)
 
const int Sz = 1 << 20;
char buf[Sz], *p1, *p2;
#define gc() p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Sz, stdin), p1 == p2) ? EOF : *p1++
 
void read(char &c) { c = gc(); while (isspace(c)) c = gc(); }
 
void read(string &s) { 
    s = ""; char c = gc(); 
    while (isspace(c)) c = gc();
    while (!isspace(c)) s += c, c = gc(); 
}
 
void read(ll &x) {
    x = 0; int f = 0; char c = gc();
    while (!isdigit(c)) f |= c == '-', c = gc();
    while (isdigit(c)) x = (x << 1) + (x << 3) + (c ^ 48), c = gc();
    f ? x = -x : 0;
}
 
template<typename T>
void read(int n, T *a) { for (int i = 1; i <= n; ++i) read(a[i]); }

template<typename T, typename ...Args> 
void read(T &x, Args &...args) { read(x); read(args...); }

void print(ll x) { printf("%lld", x); }
void print(string s) { printf("%s", s.c_str()); }
void print(const char *s) { printf("%s", s); }

template<typename T, typename ...Args> 
void print(T x, Args ...args) { print(x); print(args...); }

template<typename T> 
void print_(T x) { print(x); putchar(' ');  }

template<typename T, typename ...Args> 
void print_(T x, Args ...args) { print(x); putchar(' '); print_(args...); }
 
template<typename T>
void print_(int n, T *a) { for (int i = 1; i <= n; ++i) print_(a[i]); }
 
template<typename ...Args> 
void print__(Args ...args) { print_(args...); putchar('\n'); }
 
/*
 
read(char, string, int, ll)
read(n, *a)
read(...)
print(int, ll, string, char*)
print(...)
print_() <- print()
print_(n, *a)
print__() <- print_()
 
*/

int n, a[N], cost[N], t1[N], t2[N];
vector <int> edge[N];
pii get(int id, int t){
  if (a[id] > 0) return {a[id] + t, t};
  return {t, -a[id] + t};
}
void dfs(int p, int fa){
  for (auto to : edge[p]) if (to != fa){
    dfs(to, p);
  }
  auto cul = [&](int t){
    int ret = 2 * t + abs(a[p]);
    for (auto to : edge[p]) if (to != fa){
      auto [l1, r1] = get(p, t);
      auto [l2, r2] = get(to, t1[to]);
      ret += cost[to] - min(l1, l2) - min(r1, r2);
      int d = min(l1 - l2, r1 - r2);
      if (d > 0) ret -= min(d, t2[to] - t1[to]);
    }
    return ret;
  };
  int l = 0, r = 5e15, st2 = -1;
  while (l <= r){
    int mid = (l + r) >> 1;
    int x = cul(mid), y = cul(mid + 1);
    if (y - x == 2) st2 = mid, r = mid - 1;
    else l = mid + 1;
  }
  int st1 = st2;
  l = 0, r = st1 - 1;
  while (l <= r){
    int mid = (l + r) >> 1;
    int x = cul(mid), y = cul(mid + 1);
    if (y - x == 1) st1 = mid, r = mid - 1;
    else l = mid + 1;
  }
  cost[p] = cul(st1), t1[p] = st1, t2[p] = st2;
  // cerr << p << ' ' << cost[p] << ' ' << t1[p] << ' ' << t2[p] << endl;
}
void solve(){
  // cin >> n;
  read(n);
  for (int i = 1; i <= n; i ++) read(a[i]), edge[i].clear();
  for (int i = 1; i < n; i ++){
    int u, v; read(u, v);
    edge[u].pb(v), edge[v].pb(u);
  }
  // return;
  dfs(1, 1);
  cout << cost[1] << '\n';
}
signed main(){
  // cin.tie(0)->sync_with_stdio(0);
  int _ = 1; read(_);//cin >> _;
  while (_ --) solve();
	return 0;
}