// #define _GLIBCXX_DEBUG
#include <bits/stdc++.h>
#include <bits/extc++.h>
#define $0 get<0>
#define $1 get<1>
#define $2 get<2>
#define $3 get<3>
#define fi first
#define se second
#define gcd __gcd
#define pbds __gnu_pbds
#define pb emplace_back
#define mkpair make_pair
#define bstr basic_string
#define mktuple make_tuple
#define all(v) begin(v),end(v)
#define parity __builtin_parityll
#define popcount __builtin_popcountll
#define seed chrono::steady_clock::now().time_since_epoch().count
using namespace std;
using u16=unsigned short;
using i16=short;
using u32=unsigned int;
using u64=unsigned long long;
using i64=long long;
#ifdef __SIZEOF_INT128__
using u128=unsigned __int128;
using i128=__int128;
#else
using u128=u64;
using i128=i64;
#endif
struct hash64{static constexpr u64 _s(u64 x)
{return x+=0x9e3779b97f4a7c15,x=(x^(x>>30))*0xbf58476d1ce4e5b9,
x=(x^(x>>27))*0x94d049bb133111eb,x^(x>>31);}
size_t operator()(u64 x)const{static const u64 f=seed();return _s(x+f);}};
template<class K,class V>using umap=pbds::gp_hash_table<K,V,hash64>;
template<class T,class C=less<T>>using bst=pbds::tree<T,pbds::null_type,C,
pbds::rb_tree_tag,pbds::tree_order_statistics_node_update>;
#define _t template<class T>
_t constexpr T lowbit(T x){return x&-x;}
_t constexpr T lg(T x){return x?__lg(x):0;}
_t constexpr T ctz(T x){return x?__builtin_ctzll(x):0;}
_t constexpr bool chkmax(T&x,T y){return y>x?(x=y,1):0;}
_t constexpr bool chkmin(T&x,T y){return y<x?(x=y,1):0;}
template<class T,class F>T bisect_first(T l,T r,F&&f,T a=-1)
{for(T m;l<=r;f(m)?(a=m,r=m-1):(l=m+1))m=(l+r)>>1;return a;}
template<class T,class F>T bisect_last(T l,T r,F&&f,T a=-1)
{for(T m;l<=r;f(m)?(a=m,l=m+1):(r=m-1))m=(l+r)>>1;return a;}
template<class T1,class T2>ostream&operator<<(ostream&out,const pair<T1,T2>&p)
{return out<<"("<<p.fi<<", "<<p.se<<")";}
template<class T1,class T2>istream&operator>>(istream&in,pair<T1,T2>&p)
{return in>>p.fi>>p.se;}
template<class T,typename=decltype(declval<T>().begin()),
typename=enable_if_t<!is_same<decay_t<T>,string>::value>>
ostream&operator<<(ostream&out,const T&v){int n=v.size();
out<<"[";for(auto&x:v)out<<x<<(--n?", ":"");return out<<"]";}
#if __cplusplus>=201703L
_t constexpr bool is_i128=is_same_v<T,i128>||is_same_v<T,u128>;
template<class T,enable_if_t<is_i128<T>,int> =0>
istream&operator>>(istream&in,T&v){string s;in>>s,v=0;bool n=s[0]=='-';
for(int i=n;i<(int)s.size();i++){v=(v<<1)+(v<<3)+(s[i]^48);}return n?v=-v:v,in;}
template<class T,enable_if_t<is_i128<T>,int> =0>
ostream&operator<<(ostream&out,T v){if(v==0)return out<<0;if(v<0)out<<'-',v=-v;
string s;for(;v>0;v/=10)s+=v%10+'0';reverse(all(s));return out<<s;}
#endif
#undef _t
mt19937 rand32(seed());
mt19937_64 rand64(seed());
#undef assert
#ifdef SPN_LOCAL
#define assert(x) (x)?void():(cerr<<"Assertion Failed On Line "<<__LINE__<<endl,exit(0))
void _o(auto&&...x){int f=1;((cerr<<(f?"":", ")<<x,f=0),...);}
#define mdebug(...) (cerr<<"On Line "<<__LINE__<<": {"<<#__VA_ARGS__<<"} = [", \
_o(__VA_ARGS__),cerr<<"]\n")
#define debug(x) (cerr<<"On Line "<<__LINE__<<": "<<#x<<" = "<<(x)<<endl)
#define FILE(x) void()
#define FLOCAL(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FDEBUG(x) freopen(x".txt","w",stderr)
#else
#define mdebug(...) void()
#define assert(x) void()
#define debug(x) void()
#define FILE(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FLOCAL(x) void()
#define FDEBUG(x) void()
#endif //SPN_LOCAL

// #define int long long
const int N = 2e6 + 5;
const i64 inf = 1e18;
int n; i64 a[N];
bstr<int> e[N];

i64 f[N][2][2];
void dfs(int u, int fa) {
    i64 g[3][3];
    for (int i = 0; i < 3; i++) 
        fill(g[i], g[i]+3, -inf);
    g[0][0] = 0;
    for (int v : e[u]) if (v != fa) {
        dfs(v, u);
        i64 g0[3][3];
        memcpy(g0, g, sizeof(g));
        // memset(g, 0xcf, sizeof(g));
        for (int i : {0, 1, 2})
            for (int j : {0, 1, 2})
            for (int i2 : {0, 1})
            for (int j2 : {0, 1}) {
                if (i + i2 > 2) continue;
                if (j + j2 > 2) continue;
                if (g0[i][j] == -inf || f[v][i2][j2] == -inf) continue;
                chkmax(g[i+i2][j+j2], g0[i][j] + f[v][i2][j2]);
            }
    }
    f[u][0][0] = f[u][0][1] = f[u][1][0] = f[u][1][1] = -inf;
    for (int x = -1; x <= 1; x++) {
        for (int i : {0, 1, 2}) for (int j : {0, 1, 2}) {
            if (g[i][j] == -inf) continue;
            int ni = max(0, i + x);
            int nj = max(0, j - x);
            if (ni > 1 || nj > 1) continue;
            // assert(ni <= 1 && nj <= 1);
            chkmax(f[u][ni][nj], g[i][j] + x * a[u]);
        }
    }
}

void _main() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1, u, v; i < n; i++) 
        cin >> u >> v, e[u] += v, e[v] += u;
    dfs(1, -1);
    cout << max({f[1][0][0], f[1][0][1], 
        f[1][1][0], f[1][1][1]}) << '\n';
} signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr), cerr.tie(nullptr);
    
    int t = 1; for (cin >> t; t--; ) _main();
    return 0;
}