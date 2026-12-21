#include <iostream>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <cassert>
#include <utility>
#include <queue>
#include <stack>
#include <vector>
#include <map>
#include <set>
#include <bitset>
#include <random>

#define rep(i,l,r) for (int i = (l); i <= (r); i ++ )
#define per(i,r,l) for (int i = (r); i >= (l); i -- )
#define Rep(i,l,r) for (long long i = (l); i <= (r); i ++ )
#define Per(i,r,l) for (long long i = (r); i >= (l); i -- )
#define debug(x) cout << #x << '=' << x << '\n'
#define all(vc) vc.begin(), vc.end()
#define SZ(x) ((int)(x).size())
#define lwb lower_bound
#define upr upper_bound
#define pb push_back
#define x0 __xx00
#define y0 __yy00
#define x1 __xx11
#define y1 __yy11
#define fi first
#define se second
#define clean(e) while(!e.empty()) e.pop()

using namespace std;


const int Base = 10;
constexpr int md = (int)1e9 + 7;
bool Mbe;


typedef unsigned long long ULL;
typedef long double LDB;
typedef long long LL;
typedef double DB;
typedef pair<int, int> PII;
typedef pair<LL, LL> PLL;
typedef __int128 i128;
typedef vector<int> VI;
typedef vector<LL> VLI;
typedef set<int> SI;
typedef set<LL> SLI;

void yes(bool a) {cout << (a? "yes": "no") << '\n';}
void YES(bool a) {cout << (a? "YES": "NO") << '\n';}
void Yes(bool a) {cout << (a? "Yes": "No") << '\n';}
void possible(bool a) { cout << (a? "possible": "impossible") << '\n'; }
void Possible(bool a) { cout << (a? "Possible": "Impossible") << '\n'; }
void POSSIBLE(bool a) { cout << (a? "POSSIBLE": "IMPOSSIBLE") << '\n'; }

int cid;

mt19937 rd(time(0));
LL rnd(LL l, LL r) {
    return (LL)abs((int)rd()) * abs((int)rd()) % (r - l + 1) + l;
}


template <typename T>
T inv(const T& x, const T& y) {
    assert(x != 0);
    T u = 0, v = 1, a = x, m = y, t;
    while (a != 0) {
        t = m / a;
        swap(a, m -= t * a);
        swap(u -= t * v, v);
    }
    assert(m == 1);
    return u;
}

template <typename T>
class Modular {
public:
    using Type = typename decay<decltype(T::value)>::type;

    constexpr Modular() : value() {}
    template <typename U> Modular(const U& x) { value = normalize(x); }

    template <typename U>
    static Type normalize(const U& x) {
        Type v = static_cast<Type>((-mod() <= x && x < mod()) ? x : x % mod());
        if (v < 0) v += mod();
        return v;
    }

    const Type& operator()() const { return value; }
    template <typename U> explicit operator U() const { return static_cast<U>(value); }
    constexpr static Type mod() { return T::value; }

    Modular& operator+=(const Modular& other) {
        if ((value += other.value) >= mod()) value -= mod();
        return *this;
    }
    Modular& operator-=(const Modular& other) {
        if ((value -= other.value) < 0) value += mod();
        return *this;
    }
    template <typename U> Modular& operator+=(const U& other) { return *this += Modular(other); }
    template <typename U> Modular& operator-=(const U& other) { return *this -= Modular(other); }
    Modular& operator++() { return *this += 1; }
    Modular& operator--() { return *this -= 1; }
    Modular operator++(int) {
        Modular result(*this);
        *this += 1;
        return result;
    }
    Modular operator--(int) {
        Modular result(*this);
        *this -= 1;
        return result;
    }
    Modular operator-() const { return Modular(-value); }

    template <typename U = T>
    typename enable_if<is_same<typename Modular<U>::Type, int>::value, Modular>::type& operator*=(const Modular& rhs) {
#ifdef _WIN32
        uint64_t x = static_cast<int64_t>(value) * static_cast<int64_t>(rhs.value);
        uint32_t xh = static_cast<uint32_t>(x >> 32), xl = static_cast<uint32_t>(x), d, m;
        asm(
            "divl %4; \n\t"
            : "=a"(d), "=d"(m)
            : "d"(xh), "a"(xl), "r"(mod()));
        value = m;
#else
        value = normalize(static_cast<int64_t>(value) * static_cast<int64_t>(rhs.value));
#endif
        return *this;
    }
    template <typename U = T>
    typename enable_if<is_same<typename Modular<U>::Type, long long>::value, Modular>::type& operator*=(const Modular& rhs) {
        long long q = static_cast<long long>(static_cast<long double>(value) * rhs.value / mod());
        value = normalize(value * rhs.value - q * mod());
        return *this;
    }
    template <typename U = T>
    typename enable_if<!is_integral<typename Modular<U>::Type>::value, Modular>::type& operator*=(const Modular& rhs) {
        value = normalize(value * rhs.value);
        return *this;
    }

    Modular& operator/=(const Modular& other) { return *this *= Modular(inv(other.value, mod())); }

    friend const Type& abs(const Modular& x) { return x.value; }
    template <typename U> friend bool operator==(const Modular<U>& lhs, const Modular<U>& rhs);
    template <typename U> friend bool operator<(const Modular<U>& lhs, const Modular<U>& rhs);
    template <typename V, typename U> friend V& operator>>(V& stream, Modular<U>& number);

private:
    Type value;
};

template <typename T> bool operator==(const Modular<T>& lhs, const Modular<T>& rhs) { return lhs.value == rhs.value; }
template <typename T, typename U> bool operator==(const Modular<T>& lhs, U rhs) { return lhs == Modular<T>(rhs); }
template <typename T, typename U> bool operator==(U lhs, const Modular<T>& rhs) { return Modular<T>(lhs) == rhs; }

template <typename T> bool operator!=(const Modular<T>& lhs, const Modular<T>& rhs) { return !(lhs == rhs); }
template <typename T, typename U> bool operator!=(const Modular<T>& lhs, U rhs) { return !(lhs == rhs); }
template <typename T, typename U> bool operator!=(U lhs, const Modular<T>& rhs) { return !(lhs == rhs); }

template <typename T> bool operator<(const Modular<T>& lhs, const Modular<T>& rhs) { return lhs.value < rhs.value; }

template <typename T> Modular<T> operator+(const Modular<T>& lhs, const Modular<T>& rhs) { return Modular<T>(lhs) += rhs; }
template <typename T, typename U> Modular<T> operator+(const Modular<T>& lhs, U rhs) { return Modular<T>(lhs) += rhs; }
template <typename T, typename U> Modular<T> operator+(U lhs, const Modular<T>& rhs) { return Modular<T>(lhs) += rhs; }

template <typename T> Modular<T> operator-(const Modular<T>& lhs, const Modular<T>& rhs) { return Modular<T>(lhs) -= rhs; }
template <typename T, typename U> Modular<T> operator-(const Modular<T>& lhs, U rhs) { return Modular<T>(lhs) -= rhs; }
template <typename T, typename U> Modular<T> operator-(U lhs, const Modular<T>& rhs) { return Modular<T>(lhs) -= rhs; }

template <typename T> Modular<T> operator*(const Modular<T>& lhs, const Modular<T>& rhs) { return Modular<T>(lhs) *= rhs; }
template <typename T, typename U> Modular<T> operator*(const Modular<T>& lhs, U rhs) { return Modular<T>(lhs) *= rhs; }
template <typename T, typename U> Modular<T> operator*(U lhs, const Modular<T>& rhs) { return Modular<T>(lhs) *= rhs; }

template <typename T> Modular<T> operator/(const Modular<T>& lhs, const Modular<T>& rhs) { return Modular<T>(lhs) /= rhs; }
template <typename T, typename U> Modular<T> operator/(const Modular<T>& lhs, U rhs) { return Modular<T>(lhs) /= rhs; }
template <typename T, typename U> Modular<T> operator/(U lhs, const Modular<T>& rhs) { return Modular<T>(lhs) /= rhs; }

template <typename T, typename U>
Modular<T> qpow(const Modular<T>& a, const U& b) {
    assert(b >= 0);
    Modular<T> x = a, res = 1;
    for (U p = b; p; x *= x, p >>= 1)
        if (p & 1) res *= x;
    return res;
}

template <typename T> bool IsZero(const Modular<T>& number) { return number() == 0; }
template <typename T> string to_string(const Modular<T>& number) { return to_string(number()); }

template <typename U, typename T> U& operator<<(U& stream, const Modular<T>& number) { return stream << number(); }

template <typename U, typename T>
U& operator>>(U& stream, Modular<T>& number) {
    typename common_type<typename Modular<T>::Type, long long>::type x;
    stream >> x;
    number.value = Modular<T>::normalize(x);
    return stream;
}

// using ModType = int;
// struct VarMod { static ModType value; };
// ModType VarMod::value;
// ModType& md = VarMod::value;// for mod can change
// using Mint = Modular<VarMod>;

using Mint = Modular<std::integral_constant<decay<decltype(md)>::type, md>>;

struct Fact {
    vector<Mint> fact, factinv;
    const int n;
    Fact(const int& _n) : n(_n), fact(_n + 1, Mint(1)), factinv(_n + 1) {
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
        factinv[n] = inv(fact[n](), md);
        for (int i = n; i; --i) factinv[i - 1] = factinv[i] * i;
    }
    Mint C(const int& n, const int& k) {
        if (n < 0 || k < 0 || n < k) return 0;
        return fact[n] * factinv[k] * factinv[n - k];
    }
    Mint A(const int& n, const int& k) {
        if (n < 0 || k < 0 || n < k) return 0;
        return fact[n] * factinv[n - k];
    }
};
namespace NTT {
    const int N = 2e5 + 5, G = 3;
    Mint qpow(Mint a, int b, int p) { Mint res = 1; while (b) { if (b & 1) res *= a; b >>= 1, a = a * a; } return res; }
    int rev[N];
    void ntt(Mint* a, int len, int flg) {
        rep(i, 0, len - 1) if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (int i = 1; i < len; i <<= 1) {
            Mint gn = qpow(G, (md - 1) / (i << 1), md);
            for (int j = 0; j < len; j += (i << 1)) {
                Mint g = 1;
                for (int k = 0; k < i; ++k, g = g * gn) {
                    Mint tp1 = a[k + j], tp2 = g * a[k + j + i];
                    a[k + j] = tp1 + tp2, a[k + j + i] = tp1 - tp2;
                }
            }
        }
        if (flg == 1) return;
        Mint inv = qpow(len, md - 2, md); reverse(a + 1, a + len);
        rep(i, 0, len - 1) a[i] = a[i] * inv;
    }
    void convolution(Mint* a, Mint* b, Mint* c, int n, int m) {
        int len = 1, lim = 0;
        while (len <= n + m) len <<= 1, ++lim;
        rep(i, 0, len - 1) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lim - 1));
        ntt(a, len, 1), ntt(b, len, 1);
        rep(i, 0, len - 1) a[i] *= b[i];
        ntt(a, len, -1);
        rep(i, 0, n + m) c[i] = a[i];
    }
} ;

template <typename tp> inline void tomax(tp &a, tp v) { if (a < v) a = v; }
template <typename tp> inline void tomin(tp &a, tp v) { if (v < a) a = v; }
template <typename tp> inline void read(tp &n) {
    tp x = 0, f = 1;
    char ch = getchar();
    while (ch<'0'||ch>'9') { if(ch=='-') f=-1; ch=getchar(); }
    while (ch>='0'&&ch<='9') { x = (x<<1)+(x<<3)+(ch^48); ch=getchar(); }
    n = x*f;
}
template<typename tp> inline void print(tp x) {
    if(x<0) putchar('-'), x = -x;
    if(x>9) print(x/10); putchar(x%10+'0');
}
template<typename tp> inline tp qmi(tp a, tp b, tp p) {
    tp res = 1;
    while(b) {
        if (b & 1) res = 1ll * res * a % p;
        a = 1ll * a * a % p; b >>= 1;
    }
    return res;
}
template<typename tp> inline tp gcd(tp a, tp b) { return !b? a: gcd(b, a % b); }
PLL exgcd(LL a, LL b) {
    if(!b) return {1,0};
    PLL tmp = exgcd(b, a%b);
    return {tmp.se, tmp.fi - (a/b)*tmp.se};
}
typedef class BigInteger: public vector<LL> {
    public: 
        using vector<LL>:: vector;
        void shrink() { while(size()>1u&&!back())pop_back(); }
        friend BigInteger operator + (BigInteger a, BigInteger b) { int n=max(a.size(),b.size())+1;a.resize(n,0);b.resize(n,0);rep(j,0,n-1)if((a[j]+=b[j])>=Base){a[j]-=Base;a[j+1]+=1;}a.shrink();return a; }
        friend BigInteger operator / (BigInteger a, int b) { int n=a.size(),p=0;per(j,n-1,0){p=p*Base+a[j];a[j]=p/b;p%=b;}a.shrink();return a; }
        friend BigInteger operator * (BigInteger a, BigInteger b) { int n=a.size(),m=b.size();BigInteger c(n+m,0);rep(i,0,n-1)for(int j=0,s=i;j<m;j++,s++){c[s]+=a[i]*b[j];c[s+1]+=c[s]/Base;c[s]%=Base;}for(int i=1;i<n+m;i++){c[i]+=c[i-1]/Base;c[i-1]%=Base;}while(c.size()>1u&&!c.back())c.pop_back();return c; }
        friend istream& operator >> (istream& is, BigInteger& a) { string s;cin>>s;int n=s.size();per(j,n-1,0)a.pb(s[j]-'0');return is; }
        friend ostream& operator << (ostream& os, BigInteger& a) { int n=a.size();per(j,n-1,0)print(a[j]);return os; }
} BigInteger;

const int N = 6e3 + 5;
int n, a[N], k;
VI g[N];
Mint ans = 0;
int dep[N];
int l[N], r[N];
int tot, dfn[N], bel[N];
int R[N];
Mint mul[N], sum[N];
int cnt[N], S[N][N], T;
VI vc;
VI Dmin[N][N], Dmax[N][N];
Mint cmin[N], cmax[N];

void dfs(int x, int fa) {
    dfn[++tot] = x;
    l[x] = tot;
    for (auto to: g[x]) {
        if (to == fa) continue;
        dep[to] = dep[x] + 1;
        dfs(to, x);
    }
    r[x] = tot;
}

int rk(int x) {
    int pos = lwb(all(vc), x) - vc.begin();
    if (pos < SZ(vc) && vc[pos] == x) return pos + 1;
    else return -1;
}

void print() {
    cout << "vc: siz=" << SZ(vc) << '\n';
    cout << "[";
    for (auto x: vc) cout << x << ',';
    cout << "end]\n\n";
}

void calc(int root) {
    dep[root] = tot = 0;
    dfs(root, 0);
    rep(j, root + 1, n) if (dep[j] == abs(a[j] - a[root]) - k) ans += 1;
    if (k > 0) return;
    if (k & 1) return;
    // if (root ^ 2) return;

    rep(i, 1, T) mul[i] = 1, sum[i] = 0;

    int kmid = ((-k) >> 1);
    rep(i, 0, SZ(g[root]) - 1) {
        int son = g[root][i];
        rep(x, l[son], r[son]) bel[dfn[x]] = i;
    }
    if (dep[root] == kmid) mul[R[root]] *= 2, sum[R[root]] += 1;
    rep(i, 0, SZ(g[root]) - 1) {
        int son = g[root][i];
        rep(j, 1, T) cnt[j] = 0, S[i][j] = 0;
        rep(j, 1, T) Dmin[i][j].clear(), Dmax[i][j].clear();
        rep(x, l[son], r[son]) {
            int u = dfn[x];
            if (dep[u] == kmid) cnt[R[u]] += 1;
            if (~rk(dep[u] + a[u])) Dmin[i][rk(dep[u] + a[u])].pb(a[u]);
            if (~rk(dep[u] - a[u])) Dmax[i][rk(dep[u] - a[u])].pb(a[u]);
        }
        rep(j, 1, T) sort(all(Dmin[i][j])), sort(all(Dmax[i][j]));
        rep(j, 1, T) mul[j] *= (cnt[j] + 1), S[i][j] = cnt[j] + 1, sum[j] += cnt[j];
    }
    // cout << ans << '\n';
    rep(i, 1, T) {
        int amid = vc[i - 1];
        if (mul[i] == 1) continue;

        int mint = rk(amid + kmid), maxt = rk(kmid - amid);
        ans += mul[i];
        ans -= 1;
        rep(j, 0, SZ(g[root]) - 1) ans -= (S[j][i] - 1);
        Mint s = (dep[root] == kmid && R[root] == i);
        ans -= s;
        rep(j, 0, SZ(g[root]) - 1) {
            ans -= (S[j][i] - 1) * s;
            s += S[j][i] - 1;
        }

        Mint Smin = 0, Smax = 0;
        Mint smin = 0, smax = 0;
        rep(j, 0, SZ(g[root]) - 1) {
            cmin[j] = (int)(lwb(all(Dmin[j][mint]), amid) - Dmin[j][mint].begin()), cmax[j] = (int)(upr(all(Dmax[j][maxt]), amid) - Dmax[j][maxt].begin());
            cmax[j] = SZ(Dmax[j][maxt]) - cmax[j];
            // cout << g[root][j] << ' ' << cmin[j] << ' ' << cmax[j] << ' ' << mul[i] << ' ' << ' ' << '\n';
            ans -= (cmin[j] * smax + cmax[j] * smin);
            ans -= (cmax[j] + cmin[j]) * (sum[i] - S[j][i] + 2);
            smin += cmin[j], smax += cmax[j];
            cmin[j] /= S[j][i], cmax[j] /= S[j][i];
            ans += (cmin[j] * Smax + cmax[j] * Smin) * mul[i];
            ans += cmax[j] * mul[i];
            ans += cmin[j] * mul[i];
            Smin += cmin[j], Smax += cmax[j];
        }
        // cout << ans << '\n';
    }
}


void v1ne0qrs() {

}

void solve() {
    cin >> n >> k;
    rep(i, 1, n) g[i].clear();
    rep(i, 2, n) {
        int u, v; cin >> u >> v;
        g[u].pb(v), g[v].pb(u);
    }
    vc.clear();
    rep(i, 1, n) {
        cin >> a[i], vc.pb(a[i]);
        if (k <= 0) vc.pb(((-k) >> 1) - a[i]), vc.pb(((-k) >> 1) + a[i]);
    }
    sort(all(vc)); vc.erase(unique(all(vc)), vc.end());
    rep(i, 1, n) R[i] = lwb(all(vc), a[i]) - vc.begin() + 1;
    T = SZ(vc);

    // print();

    ans = n;
    rep(i, 1, n) calc(i);
    cout << ans << '\n';
}


bool Med;

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);


/*
    
*/

    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);

    cerr << fabs(&Med - &Mbe) / 1048576.0 << "MB\n";
    v1ne0qrs();

    int T = 1;
    // cin >> cid;
    cin >> T;
    while (T--) solve();


    cerr << '\n' << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";


    return 0;
}