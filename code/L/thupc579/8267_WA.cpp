/*
刻画一下发现大概就是确定 min max, 然后递增序选一个类似毛毛虫的东西
直接值域扫描即可。
corner case: k 为负数，此时可以有菊花状物。
*/
#include<vector>//{{{
#include<iostream>
#include<algorithm>
#define F for
#define W while
#define fi first
#define se second
#define fv inline void
#define eb emplace_back
#define fn inline static
#ifdef _WIN32
#define gc _getchar_nolock
#else
#define gc getchar_unlocked
#endif
#define mset __builtin_memset
#define mcpy __builtin_memcpy
#define mmov __builtin_memmove
#define U(i,a,b) F(int i=(a);i<(int)(b);++i)
#define L(i,a,b) F(int i=(a);i<=(int)(b);++i)
#define R(i,a,b) F(int i=(a);i>=(int)(b);--i)
using u8=unsigned char;using u16=unsigned short;using u32=unsigned;using u64=unsigned long long;using u128=__uint128_t;using i8=char;using i16=short;using i64=long long;using i128=__int128_t;template<typename T=u32>fn T ur(){u32 c;W(!__builtin_isdigit(c=gc()));T r=c&15;W(__builtin_isdigit(c=gc()))r=(r<<3)+(r<<1)+(c&15);return r;}template<typename T=int>fn T sr(){u32 c;bool x=false;W(!__builtin_isdigit(c=gc()))x=c=='-';T r=c&15;W(__builtin_isdigit(c=gc()))r=(r<<3)+(r<<1)+(c&15);return x?-r:r;}using std::vector;using vi=vector<int>;using vu=vector<u32>;using str=std::string;using pi=std::pair<int,int>;using pu=std::pair<u32,u32>;template<typename T,typename... A>fv uhi(T&x,A&&...v){x=std::max(x,T{v...});} template<typename T,typename... A>fv ulo(T&x,A&&...v){x=std::min(x,T{v...});}
#if 1
constexpr u32 mod=1e9+7;fv dec(u32&x){if(x>=mod)x-=mod;}fv inc(u32&x){if((int)x<0)x+=mod;}fn u32 qpw(u32 x,u32 e){u32 r=e&1?x:1;W(e>>=1){x=(u64)x*x%mod;if(e&1)r=(u64)r*x%mod;}return r;}fv add(u32&x,u64 v){x=(x+v)%mod;}
#endif//}}}
#include <map>
fv slv();int main(){//freopen(".in","r",stdin),freopen(".out","w",stdout);
int t=ur();W(t--)slv();return 0;}
constexpr int N = 2005;
int d[N][N];
int dfn[N][N], ri[N][N];
int kf[N][N], k1f[N][N];
vi g[N];
int stk[N], tp, k, cnt;
fv dfs(int x, int f, auto &d, auto &dfn, auto &ri, auto &kf, auto &k1f) {
  stk[++tp] = x, dfn[x] = cnt++;
  kf[x] = tp >= k >> 1 ? stk[tp - (k >> 1)] : 0;
  k1f[x] = tp > k >> 1 ? stk[tp - (k >> 1) - 1] : 0;
  F(int y : g[x]) if (y != f) d[y] = d[x] + 1, dfs(y, x, d, dfn, ri, kf, k1f);
  ri[x] = cnt;
}
int a[N];
bool valid[N][N];
fv slv() {
  int n = ur(); k = sr(); L(i, 1, n) g[i].clear();
  U(i, 1, n) { int u = ur(), v = ur(); g[u].eb(v), g[v].eb(u); }
  L(i, 1, n) cnt = 1, dfs(i, 0, d[i], dfn[i], ri[i], kf[i], k1f[i]);
  L(i, 1, n) a[i] =sr();
  vi p(n);
  U(i, 0, n) p[i] = i + 1;
  std::sort(p.begin(),p.end(),[&](auto x,auto y){return a[x]<a[y];});
  u32 ans = n;
  L(i, 1, n) L(j, i + 1, n) if (valid[i][j] = valid[j][i] = d[i][j] == __builtin_abs(a[i] - a[j]) - k) ++ans;
  // L(i, 1, n) L(j, 1, n) std::cerr << d[i][j] << " \n"[j == n];
if (!(k & 1)) {
  if (k >= 0) {
    static u32 f[N][N];
    auto add = [&](int x, int y, u32 v) { dec(f[x][y] += v), inc(f[x][ri[x][y]] -= v); };
    auto sub = [&](int x, int y, u32 v) { inc(f[x][y] -= v), dec(f[x][ri[x][y]] += v); };
    k /= 2;
    U(i, 0, n) {
      int u = p[i];
      U(j, 0, i) if (valid[u][p[j]]) {
        int v = p[j];
        if (d[u][v] < k) continue;
        add(u, kf[v][u], 1); sub(u, k1f[v][u], 1);
        dec(ans += f[v][u]);
        if (d[u][v] >= k * 2) {
          add(u, kf[v][u], f[v][u]), sub(u, k1f[v][u], f[v][u]);
        }
      }
      L(j, 1, n) dec(f[i][j] += f[i][j - 1]);
    }
  } else {
    k = -(k >> 1);
    L(i,1, n) {
      std::map<int, u32> ct;
      L(j, 1, n) if (d[i][j] == k) ++ct[a[j]];
      F(auto &[_,__] : ct) {
        ans = (ans + qpw(2, __) + mod - __ * (__ - 1) / 2 - __ - 1) % mod;
      }
    }
  }
}
  std::cout << ans << '\n';
  // exit(0);
}
