// happybob | GNU++17 | 0-based, [l,r) | Entry at EOF
// [01] base  [02] nt  [03] poly  [04] algebra  [05] ds
// [06] tree  [07] graph  [08] flow  [09] str  [10] geo  [11] solve
#include <bits/stdc++.h>
using namespace std;

// ===== [01] base =====
using ll = long long;
using ull = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
using ld = long double;
using pii = pair<int, int>;
using vi = vector<int>;
constexpr ll INF = 1LL << 62;

template <class T> int sz(const T &a) {
    return int(a.size());
}

template <class T> bool ckmin(T &a, T b) {
    if (b < a) return a = b, true;
    return false;
}

template <class T> bool ckmax(T &a, T b) {
    if (a < b) return a = b, true;
    return false;
}

template <class T> void uniq(vector<T> &v) {
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
}

template <class T> int id(const vector<T> &a, const T &x) {
    return int(lower_bound(a.begin(), a.end(), x) - a.begin());
}

inline mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

inline ostream &operator<<(ostream &os, i128 x) {
    if (x < 0) os.put('-');
    u128 y = x < 0 ? -u128(x) : u128(x);
    char s[40];
    int n = 0;
    do {
        s[n++] = char('0' + y % 10);
        y /= 10;
    } while (y);
    while (n) os.put(s[--n]);
    return os;
}

inline istream &operator>>(istream &is, i128 &x) {
    string s;
    if (!(is >> s)) return is;
    bool neg = s[0] == '-';
    x = 0;
    for (int i = neg || s[0] == '+'; i < sz(s); i++) x = x * 10 + (neg ? '0' - s[i] : s[i] - '0');
    return is;
}

template <int P> struct ModInt {
    static constexpr int mod = P;
    int v;

    ModInt(ll x = 0) : v(int(x % P)) {
        if (v < 0) v += P;
    }

    ModInt &operator+=(ModInt b) {
        if ((v += b.v) >= P) v -= P;
        return *this;
    }

    ModInt &operator-=(ModInt b) {
        if ((v -= b.v) < 0) v += P;
        return *this;
    }

    ModInt &operator*=(ModInt b) {
        v = ll(v) * b.v % P;
        return *this;
    }

    ModInt &operator/=(ModInt b) { return *this *= b.inv(); }

    friend ModInt operator+(ModInt a, ModInt b) { return a += b; }

    friend ModInt operator-(ModInt a, ModInt b) { return a -= b; }

    friend ModInt operator*(ModInt a, ModInt b) { return a *= b; }

    friend ModInt operator/(ModInt a, ModInt b) { return a /= b; }

    ModInt operator-() const { return ModInt() - *this; }

    friend bool operator==(ModInt a, ModInt b) { return a.v == b.v; }

    friend bool operator!=(ModInt a, ModInt b) { return a.v != b.v; }

    friend ostream &operator<<(ostream &o, ModInt a) { return o << a.v; }

    friend istream &operator>>(istream &i, ModInt &a) {
        ll x;
        if (i >> x) a = x;
        return i;
    }

    ModInt pow(ll k) const {
        assert(k >= 0);
        ModInt a = *this, r = 1;
        for (; k; k >>= 1, a *= a)
            if (k & 1) r *= a;
        return r;
    }

    ModInt inv() const {
        assert(v);
        return pow(P - 2);
    }
};

using mint = ModInt<998244353>;

template <class T = mint> struct Comb {
    vector<T> fac, ifac;

    explicit Comb(int n) : fac(n + 1, 1), ifac(n + 1, 1) {
        for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i;
        ifac[n] = fac[n].inv();
        for (int i = n; i; i--) ifac[i - 1] = ifac[i] * i;
    }

    T C(int n, int k) const { return k < 0 || k > n ? T(0) : fac[n] * ifac[k] * ifac[n - k]; }

    T A(int n, int k) const { return k < 0 || k > n ? T(0) : fac[n] * ifac[n - k]; }
};

// ===== [02] nt =====
namespace nt {
struct Sieve {
    vi primes, lp, phi, mu;

    explicit Sieve(int n) : lp(n + 1), phi(n + 1), mu(n + 1) {
        if (n) phi[1] = mu[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (!lp[i]) primes.push_back(i), lp[i] = i, phi[i] = i - 1, mu[i] = -1;
            for (int p : primes) {
                if (p > n / i) break;
                lp[i * p] = p;
                if (i % p == 0) {
                    phi[i * p] = phi[i] * p;
                    break;
                }
                phi[i * p] = phi[i] * (p - 1);
                mu[i * p] = -mu[i];
            }
        }
    }
};

inline ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// Merge two congruences. -1 = inconsistent, -2 = modulus overflow.
inline pair<ll, ll> crt(ll a, ll m, ll b, ll n) {
    a %= m;
    if (a < 0) a += m;
    b %= n;
    if (b < 0) b += n;
    ll x, y, g = exgcd(m, n, x, y);
    if ((b - a) % g) return {0, -1};
    i128 l = i128(m / g) * n;
    if (l > LLONG_MAX) return {0, -2};
    ll k = i128((b - a) / g) * x % (n / g);
    if (k < 0) k += n / g;
    return {a + k * m, ll(l)};
}

inline ull mul(ull a, ull b, ull p) {
    return u128(a) * b % p;
}

inline ull power(ull a, ull b, ull p) {
    ull r = 1 % p;
    for (; b; b >>= 1, a = mul(a, a, p))
        if (b & 1) r = mul(r, a, p);
    return r;
}

inline bool prime(ull n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    int s = __builtin_ctzll(n - 1);
    ull d = (n - 1) >> s;
    for (ull a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        if (a % n == 0) continue;
        ull x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        for (int j = 1; j < s && x != n - 1; j++) x = mul(x, x, n);
        if (x != n - 1) return false;
    }
    return true;
}

inline ull rho(ull n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        ull c = rng() % (n - 1) + 1, x = rng() % n, y = x;
        auto f = [&](ull v) -> ull { return (u128(v) * v + c) % n; };
        for (int t = 0; t < 4096; t++) {
            ull prod = 1, xx = x, yy = y;
            for (int k = 0; k < 64; k++) {
                x = f(x);
                y = f(f(y));
                prod = mul(prod, x > y ? x - y : y - x, n);
            }
            ull g = gcd(prod, n);
            if (g == n) {
                for (int k = 0; k < 64; k++) {
                    xx = f(xx);
                    yy = f(f(yy));
                    g = gcd(xx > yy ? xx - yy : yy - xx, n);
                    if (g > 1) break;
                }
                if (g == n) break;
            }
            if (g > 1) return g;
        }
    }
}

inline map<ull, int> factor(ull n) {
    assert(n);
    map<ull, int> ans;
    auto go = [&](auto &&self, ull x) -> void {
        if (x == 1) return;
        if (prime(x)) {
            ans[x]++;
            return;
        }
        ull d = rho(x);
        self(self, d);
        self(self, x / d);
    };
    go(go, n);
    return ans;
}

// Sum floor((a*i+b)/m), 0 <= i < n. Nonnegative arguments.
inline i128 floor_sum(ll n, ll m, ll a, ll b) {
    i128 ans = 0;
    while (true) {
        ans += i128(n) * (n - 1) / 2 * (a / m) + i128(n) * (b / m);
        a %= m;
        b %= m;
        i128 y = i128(n) * a + b;
        if (y < m) return ans;
        n = y / m;
        b = y % m;
        swap(a, m);
    }
}
} // nt

// ===== [03] poly =====
namespace poly {
using Z = ModInt<998244353>;
using Poly = vector<Z>;

inline Poly cut(Poly a, int n) {
    a.resize(n);
    return a;
}

inline void trim(Poly &a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
}

inline void ntt(Poly &a, bool inverse = false) {
    int n = sz(a);
    assert(n && !(n & (n - 1)) && n <= (1 << 23));
    for (int i = 1, j = 0; i < n; i++) {
        int b = n >> 1;
        while (j & b) j ^= b, b >>= 1;
        j ^= b;
        if (i < j) swap(a[i], a[j]);
    }
    static Poly w{0, 1};
    for (int h = sz(w); h < n; h *= 2) {
        w.resize(2 * h);
        Z r = Z(3).pow((Z::mod - 1) / (2 * h));
        for (int i = h / 2; i < h; i++) w[2 * i] = w[i], w[2 * i + 1] = w[i] * r;
    }
    for (int h = 1; h < n; h *= 2)
        for (int i = 0; i < n; i += 2 * h)
            for (int j = 0; j < h; j++) {
                Z x = a[i + j], y = a[i + j + h] * w[h + j];
                a[i + j] = x + y;
                a[i + j + h] = x - y;
            }
    if (inverse) {
        reverse(a.begin() + 1, a.end());
        Z t = Z(n).inv();
        for (Z &x : a) x *= t;
    }
}

inline Poly mul(Poly a, Poly b) {
    if (a.empty() || b.empty()) return {};
    int m = sz(a) + sz(b) - 1;
    if (min(sz(a), sz(b)) <= 32) {
        Poly c(m);
        for (int i = 0; i < sz(a); i++)
            for (int j = 0; j < sz(b); j++) c[i + j] += a[i] * b[j];
        return c;
    }
    int n = 1;
    while (n < m) n *= 2;
    a.resize(n);
    b.resize(n);
    ntt(a);
    ntt(b);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    ntt(a, true);
    a.resize(m);
    return a;
}

inline Poly deriv(const Poly &a) {
    Poly b(max(0, sz(a) - 1));
    for (int i = 1; i < sz(a); i++) b[i - 1] = a[i] * i;
    return b;
}

inline Poly integ(const Poly &a) {
    static Poly iv{0, 1};
    for (int i = sz(iv); i <= sz(a); i++) iv.push_back(-iv[Z::mod % i] * (Z::mod / i));
    Poly b(sz(a) + 1);
    for (int i = 0; i < sz(a); i++) b[i + 1] = a[i] * iv[i + 1];
    return b;
}

inline Poly pref(const Poly &a, int n) {
    return Poly(a.begin(), a.begin() + min(n, sz(a)));
}

inline Poly inv(const Poly &a, int n) {
    if (!n) return {};
    assert(!a.empty() && a[0] != 0);
    Poly b{a[0].inv()};
    while (sz(b) < n) {
        int m = min(n, 2 * sz(b));
        Poly c = cut(mul(pref(a, m), b), m);
        for (Z &x : c) x = -x;
        c[0] += 2;
        b = cut(mul(b, move(c)), m);
    }
    return b;
}

inline Poly ln(const Poly &a, int n) {
    if (!n) return {};
    assert(!a.empty() && a[0] == 1);
    return integ(cut(mul(deriv(pref(a, n)), inv(a, n)), n - 1));
}

inline Poly exp(const Poly &a, int n) {
    if (!n) return {};
    assert(a.empty() || a[0] == 0);
    Poly b{1};
    while (sz(b) < n) {
        int m = min(n, 2 * sz(b));
        Poly c = ln(b, m);
        for (int i = 0; i < m; i++) c[i] = (i < sz(a) ? a[i] : Z(0)) - c[i];
        c[0] += 1;
        b = cut(mul(b, move(c)), m);
    }
    return b;
}

inline Poly power(const Poly &a, ll k, int n) {
    assert(k >= 0);
    if (!n) return {};
    if (!k) return cut({1}, n);
    int s = 0;
    while (s < sz(a) && a[s] == 0) s++;
    if (s == sz(a) || i128(s) * k >= n) return Poly(n);
    int m = n - s * k;
    Z z = a[s].inv();
    Poly b(m);
    for (int i = 0; i < m && i + s < sz(a); i++) b[i] = a[s + i] * z;
    b = ln(b, m);
    for (Z &x : b) x *= k;
    b = exp(b, m);
    z = a[s].pow(k);
    for (Z &x : b) x *= z;
    b.insert(b.begin(), n - m, Z(0));
    return b;
}

// root^2 = a[0] != 0. Choose the branch by passing root.
inline Poly sqrt(const Poly &a, int n, Z root = 1) {
    if (!n) return {};
    assert(!a.empty() && root != 0 && root * root == a[0]);
    Poly b{root};
    Z half = Z(2).inv();
    while (sz(b) < n) {
        int m = min(n, 2 * sz(b));
        Poly c = cut(mul(pref(a, m), inv(b, m)), m);
        b.resize(m);
        for (int i = 0; i < m; i++) b[i] = (b[i] + c[i]) * half;
    }
    return b;
}

inline pair<Poly, Poly> divmod(Poly a, Poly b) {
    trim(a);
    trim(b);
    assert(!b.empty());
    int n = sz(a) - sz(b) + 1;
    if (n <= 0) return {{}, a};
    Poly ar(a.rbegin(), a.rbegin() + n), br(b.rbegin(), b.rend());
    Poly q = cut(mul(move(ar), inv(br, n)), n);
    reverse(q.begin(), q.end());
    Poly p = mul(b, q);
    a.resize(sz(b) - 1);
    for (int i = 0; i < sz(a); i++) a[i] -= p[i];
    trim(a);
    return {q, a};
}

// op = '^', '|', '&'
inline void fwt(Poly &a, char op, bool inverse = false) {
    int n = sz(a);
    assert(n && !(n & (n - 1)));
    assert(op == '^' || op == '|' || op == '&');
    for (int h = 1; h < n; h *= 2)
        for (int i = 0; i < n; i += h * 2)
            for (int j = 0; j < h; j++) {
                Z &x = a[i + j], &y = a[i + j + h];
                if (op == '^') {
                    Z t = x;
                    x += y;
                    y = t - y;
                }
                if (op == '|') y += inverse ? -x : x;
                if (op == '&') x += inverse ? -y : y;
            }
    if (inverse && op == '^') {
        Z t = Z(n).inv();
        for (Z &x : a) x *= t;
    }
}

// Berlekamp-Massey: a[i] = sum c[j-1] * a[i-j], j=1..d
inline Poly bm(const Poly &a) {
    Poly c{1}, b{1};
    int d = 0, m = 1;
    Z last = 1;
    for (int i = 0; i < sz(a); i++) {
        Z delta = a[i];
        for (int j = 1; j <= d; j++) delta += c[j] * a[i - j];
        if (delta == 0) {
            m++;
            continue;
        }
        Poly old = c;
        Z t = delta / last;
        c.resize(max(sz(c), sz(b) + m));
        for (int j = 0; j < sz(b); j++) c[j + m] -= t * b[j];
        if (2 * d <= i) {
            d = i + 1 - d;
            b = move(old);
            last = delta;
            m = 1;
        } else
            m++;
    }
    c.resize(d + 1);
    c.erase(c.begin());
    for (Z &x : c) x = -x;
    return c;
}

// Bostan-Mori
inline Z nth(Poly a, const Poly &c, ull k) {
    int d = sz(c);
    assert(sz(a) >= d);
    if (!d) return 0;
    a.resize(d);
    Poly q{1};
    for (Z x : c) q.push_back(-x);
    Poly p = cut(mul(a, q), d);
    while (k) {
        Poly r = q;
        for (int i = 1; i <= d; i += 2) r[i] = -r[i];
        Poly u = mul(p, r), v = mul(q, r);
        for (int i = 0; i < d; i++) p[i] = u[i * 2 + (k & 1)];
        for (int i = 0; i <= d; i++) q[i] = v[i * 2];
        k >>= 1;
    }
    return p[0] / q[0];
}
} // poly

// ===== [04] algebra =====
namespace algebra {
struct Basis {
    ull b[64] = {};
    int rank = 0;

    bool add(ull x) {
        for (int i = 63; i >= 0; i--)
            if (x >> i & 1) {
                if (!b[i]) {
                    b[i] = x;
                    rank++;
                    return true;
                }
                x ^= b[i];
            }
        return false;
    }

    ull best(ull x = 0) const {
        for (int i = 63; i >= 0; i--) x = max(x, x ^ b[i]);
        return x;
    }

    bool has(ull x) const {
        for (int i = 63; i >= 0; i--) x = min(x, x ^ b[i]);
        return !x;
    }
};

using Mat = vector<vector<mint>>;

inline Mat mul(const Mat &a, const Mat &b) {
    Mat c(sz(a), vector<mint>(sz(b[0])));
    for (int i = 0; i < sz(a); i++)
        for (int k = 0; k < sz(b); k++)
            if (a[i][k] != 0)
                for (int j = 0; j < sz(b[0]); j++) c[i][j] += a[i][k] * b[k][j];
    return c;
}

inline Mat power(Mat a, ull k) {
    Mat b(sz(a), vector<mint>(sz(a)));
    for (int i = 0; i < sz(a); i++) b[i][i] = 1;
    for (; k; k >>= 1, a = mul(a, a))
        if (k & 1) b = mul(b, a);
    return b;
}

// Augmented matrix. Return nullity (-1 if inconsistent) and one solution.
inline pair<int, vector<mint>> gauss(Mat a) {
    int n = sz(a), m = sz(a[0]) - 1, r = 0;
    vector<mint> x(m);
    vi pivot;
    for (int j = 0; j < m; j++) {
        int p = r;
        while (p < n && a[p][j] == 0) p++;
        if (p == n) continue;
        swap(a[p], a[r]);
        pivot.push_back(j);
        mint inv = a[r][j].inv();
        for (int k = j; k <= m; k++) a[r][k] *= inv;
        for (int i = 0; i < n; i++)
            if (i != r && a[i][j] != 0) {
                mint v = a[i][j];
                for (int k = j; k <= m; k++) a[i][k] -= v * a[r][k];
            }
        r++;
    }
    for (int i = r; i < n; i++)
        if (a[i][m] != 0) return {-1, {}};
    for (int i = 0; i < r; i++) x[pivot[i]] = a[i][m];
    return {m - r, x};
}
} // algebra

// ===== [05] ds =====
namespace ds {
struct DSU {
    vi p;
    int cnt;

    explicit DSU(int n) : p(n, -1), cnt(n) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }

    int size(int x) { return -p[find(x)]; }

    bool join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);
        p[x] += p[y];
        p[y] = x;
        cnt--;
        return true;
    }
};

struct Rollback {
    vi p;
    vector<pii> hist;

    explicit Rollback(int n) : p(n, -1) {}

    int find(int x) const {
        while (p[x] >= 0) x = p[x];
        return x;
    }

    int snap() const { return sz(hist); }

    bool join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);
        hist.emplace_back(y, p[y]);
        p[x] += p[y];
        p[y] = x;
        return true;
    }

    void undo(int t) {
        while (snap() > t) {
            auto [y, v] = hist.back();
            hist.pop_back();
            p[p[y]] -= v;
            p[y] = v;
        }
    }
};

template <class T = ll> struct BIT {
    int n;
    vector<T> f;

    explicit BIT(int n) : n(n), f(n + 1) {}

    void add(int i, T x) {
        for (++i; i <= n; i += i & -i) f[i] += x;
    }

    T sum(int r) const {
        T s{};
        for (; r; r -= r & -r) s += f[r];
        return s;
    }

    T sum(int l, int r) const { return sum(r) - sum(l); }

    // First 0-based index whose inclusive prefix >= k, or n.
    int kth(T k) const {
        int x = 0;
        for (int h = 1 << (31 - __builtin_clz(n)); h; h >>= 1)
            if (x + h <= n && f[x + h] < k) x += h, k -= f[x];
        return x;
    }
};

template <class T = ll> struct Sparse {
    vector<vector<T>> f;

    static T op(T a, T b) { return min(a, b); }

    explicit Sparse(const vector<T> &a) : f{a} {
        for (int h = 1; h * 2 <= sz(a); h *= 2) {
            vector<T> b(sz(a) - 2 * h + 1);
            for (int i = 0; i < sz(b); i++) b[i] = op(f.back()[i], f.back()[i + h]);
            f.push_back(move(b));
        }
    }

    T get(int l, int r) const {
        int j = 31 - __builtin_clz(r - l);
        return op(f[j][l], f[j][r - (1 << j)]);
    }
};

struct Seg {
    struct Info {
        ll sum = 0, mn = INF, mx = -INF;
    };

    static Info merge(Info a, Info b) { return {a.sum + b.sum, min(a.mn, b.mn), max(a.mx, b.mx)}; }

    int n;
    vector<Info> t;
    vector<ll> tag;

    explicit Seg(int n) : Seg(vector<ll>(n)) {}

    explicit Seg(const vector<ll> &a) : n(sz(a)), t(4 * n), tag(4 * n) {
        assert(n);
        build(1, 0, n, a);
    }

    void build(int p, int l, int r, const vector<ll> &a) {
        if (r - l == 1) {
            t[p] = {a[l], a[l], a[l]};
            return;
        }
        int m = (l + r) / 2;
        build(2 * p, l, m, a);
        build(2 * p + 1, m, r, a);
        pull(p);
    }

    void pull(int p) { t[p] = merge(t[2 * p], t[2 * p + 1]); }

    void apply(int p, int len, ll v) {
        tag[p] += v;
        t[p].sum += v * len;
        t[p].mn += v;
        t[p].mx += v;
    }

    void push(int p, int l, int m, int r) {
        if (tag[p]) {
            apply(2 * p, m - l, tag[p]);
            apply(2 * p + 1, r - m, tag[p]);
            tag[p] = 0;
        }
    }

    void add(int L, int R, ll v) {
        if (L < R) add(1, 0, n, L, R, v);
    }

    void add(int p, int l, int r, int L, int R, ll v) {
        if (L <= l && r <= R) {
            apply(p, r - l, v);
            return;
        }
        int m = (l + r) / 2;
        push(p, l, m, r);
        if (L < m) add(2 * p, l, m, L, R, v);
        if (m < R) add(2 * p + 1, m, r, L, R, v);
        pull(p);
    }

    Info get(int L, int R) { return L < R ? get(1, 0, n, L, R) : Info{}; }

    Info get(int p, int l, int r, int L, int R) {
        if (L <= l && r <= R) return t[p];
        int m = (l + r) / 2;
        push(p, l, m, r);
        Info a, b;
        if (L < m) a = get(2 * p, l, m, L, R);
        if (m < R) b = get(2 * p + 1, m, r, L, R);
        return merge(a, b);
    }
};

// Persistent frequency tree on [0,n)
struct PST {
    struct Node {
        int l = 0, r = 0, sum = 0;
    };

    vector<Node> t{{}};
    int n;

    explicit PST(int n) : n(n) {}

    int add(int root, int x, int delta = 1) { return add(root, 0, n, x, delta); }

    int add(int u, int l, int r, int x, int delta) {
        int p = sz(t);
        t.push_back(t[u]);
        t[p].sum += delta;
        if (r - l > 1) {
            int m = (l + r) / 2;
            if (x < m)
                t[p].l = add(t[u].l, l, m, x, delta);
            else
                t[p].r = add(t[u].r, m, r, x, delta);
        }
        return p;
    }

    int kth(int a, int b, int k) const {
        assert(k > 0 && k <= t[b].sum - t[a].sum);
        int l = 0, r = n;
        while (r - l > 1) {
            int m = (l + r) / 2, c = t[t[b].l].sum - t[t[a].l].sum;
            if (k <= c)
                r = m, a = t[a].l, b = t[b].l;
            else
                l = m, a = t[a].r, b = t[b].r, k -= c;
        }
        return l;
    }
};

// Discrete Li Chao tree, minimum. Query by index in sorted unique xs.
struct LiChao {
    struct Line {
        ll k, b;

        i128 at(ll x) const { return i128(k) * x + b; }
    };

    vector<ll> xs;
    vector<Line> lines;
    vi t;

    explicit LiChao(vector<ll> a) : xs(move(a)) {
        uniq(xs);
        assert(sz(xs));
        t.assign(4 * sz(xs), -1);
    }

    void add(ll k, ll b) {
        int u = sz(lines);
        lines.push_back({k, b});
        int p = 1, l = 0, r = sz(xs);
        while (true) {
            if (t[p] < 0) {
                t[p] = u;
                return;
            }
            int m = (l + r) / 2;
            auto better = [&](int i) { return lines[u].at(xs[i]) < lines[t[p]].at(xs[i]); };
            bool left = better(l), mid = better(m);
            if (mid) swap(u, t[p]);
            if (l + 1 == r) return;
            if (left != mid)
                r = m, p *= 2;
            else
                l = m, p = 2 * p + 1;
        }
    }

    i128 get(int i) const {
        assert(t[1] >= 0);
        int p = 1, l = 0, r = sz(xs);
        i128 ans = lines[t[1]].at(xs[i]);
        while (t[p] >= 0) {
            ckmin(ans, lines[t[p]].at(xs[i]));
            if (l + 1 == r) break;
            int m = (l + r) / 2;
            if (i < m)
                r = m, p *= 2;
            else
                l = m, p = 2 * p + 1;
        }
        return ans;
    }
};
} // ds

// ===== [06] tree =====
namespace tree {
struct HLD {
    int n;
    vi fa, dep, siz, heavy, top, in, out, rev;

    explicit HLD(const vector<vi> &g, int root = 0)
        : n(sz(g)), fa(n, -1), dep(n), siz(n, 1), heavy(n, -1), top(n), in(n), out(n), rev(n) {
        vi order{root};
        for (int i = 0; i < sz(order); i++) {
            int u = order[i];
            for (int v : g[u])
                if (v != fa[u]) {
                    fa[v] = u;
                    dep[v] = dep[u] + 1;
                    order.push_back(v);
                }
        }
        assert(sz(order) == n);
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], u = fa[v];
            siz[u] += siz[v];
            if (heavy[u] < 0 || siz[v] > siz[heavy[u]]) heavy[u] = v;
        }
        int timer = 0;
        vi st{root};
        while (!st.empty()) {
            int h = st.back();
            st.pop_back();
            for (int u = h; u != -1; u = heavy[u]) {
                top[u] = h;
                in[u] = timer;
                rev[timer++] = u;
                out[u] = in[u] + siz[u];
                for (int v : g[u])
                    if (fa[v] == u && v != heavy[u]) st.push_back(v);
            }
        }
    }

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            u = fa[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    int dist(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }

    int jump(int u, int k) const {
        if (k > dep[u]) return -1;
        while (k > dep[u] - dep[top[u]]) k -= dep[u] - dep[top[u]] + 1, u = fa[top[u]];
        return rev[in[u] - k];
    }

    template <class F> void path(int u, int v, F f, bool edge = false) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            f(in[top[u]], in[u] + 1);
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        if (in[u] + edge <= in[v]) f(in[u] + edge, in[v] + 1);
    }

    vector<pii> virtualTree(vi a) const {
        auto cmp = [&](int x, int y) { return in[x] < in[y]; };
        sort(a.begin(), a.end(), cmp);
        int m = sz(a);
        for (int i = 1; i < m; i++) a.push_back(lca(a[i - 1], a[i]));
        sort(a.begin(), a.end(), cmp);
        a.erase(unique(a.begin(), a.end()), a.end());
        vector<pii> e;
        vi st;
        for (int u : a) {
            while (!st.empty() && out[st.back()] <= in[u]) st.pop_back();
            if (!st.empty()) e.emplace_back(st.back(), u);
            st.push_back(u);
        }
        return e;
    }
};
} // tree

// ===== [07] graph =====
namespace graph {
using Graph = vector<vi>;
using WGraph = vector<vector<pair<int, ll>>>;

inline vi bfs(const Graph &g, int s) {
    vi d(sz(g), -1), q{s};
    d[s] = 0;
    for (int i = 0; i < sz(q); i++) {
        int u = q[i];
        for (int v : g[u])
            if (d[v] < 0) d[v] = d[u] + 1, q.push_back(v);
    }
    return d;
}

inline vi topo(const Graph &g) {
    vi in(sz(g)), q;
    for (auto &a : g)
        for (int u : a) in[u]++;
    for (int u = 0; u < sz(g); u++)
        if (!in[u]) q.push_back(u);
    for (int i = 0; i < sz(q); i++)
        for (int v : g[q[i]])
            if (!--in[v]) q.push_back(v);
    return q;
}

inline vector<ll> dijkstra(const WGraph &g, int s) {
    using Q = pair<ll, int>;
    priority_queue<Q, vector<Q>, greater<Q>> q;
    vector<ll> d(sz(g), INF);
    d[s] = 0;
    q.emplace(0, s);
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (du != d[u]) continue;
        for (auto [v, w] : g[u])
            if (w < INF - du && ckmin(d[v], du + w)) q.emplace(d[v], v);
    }
    return d;
}

struct Edge {
    int u, v;
    ll w;
};

inline pair<ll, vector<Edge>> kruskal(int n, vector<Edge> e) {
    sort(e.begin(), e.end(), [](Edge a, Edge b) { return a.w < b.w; });
    ds::DSU uf(n);
    ll cost = 0;
    vector<Edge> ans;
    for (auto a : e)
        if (uf.join(a.u, a.v)) cost += a.w, ans.push_back(a);
    return {cost, ans};
}

// Iterative Kosaraju. Components in topological order.
struct SCC {
    int cnt = 0;
    vi bel;

    explicit SCC(const Graph &g) : bel(sz(g), -1) {
        int n = sz(g);
        Graph rev(n);
        vi cur(n), vis(n), order, st;
        for (int u = 0; u < n; u++)
            for (int v : g[u]) rev[v].push_back(u);
        for (int s = 0; s < n; s++)
            if (!vis[s]) {
                vis[s] = 1;
                st.push_back(s);
                while (!st.empty()) {
                    int u = st.back();
                    if (cur[u] == sz(g[u])) {
                        st.pop_back();
                        order.push_back(u);
                        continue;
                    }
                    int v = g[u][cur[u]++];
                    if (!vis[v]) vis[v] = 1, st.push_back(v);
                }
            }
        reverse(order.begin(), order.end());
        for (int s : order)
            if (bel[s] < 0) {
                st.push_back(s);
                bel[s] = cnt;
                while (!st.empty()) {
                    int u = st.back();
                    st.pop_back();
                    for (int v : rev[u])
                        if (bel[v] < 0) bel[v] = cnt, st.push_back(v);
                }
                cnt++;
            }
    }
};

struct TwoSAT {
    Graph g;
    vi ans;

    explicit TwoSAT(int n) : g(2 * n), ans(n) {}

    void either(int i, bool a, int j, bool b) {
        int x = 2 * i + a, y = 2 * j + b;
        g[x ^ 1].push_back(y);
        g[y ^ 1].push_back(x);
    }

    void force(int i, bool a) { either(i, a, i, a); }

    bool solve() {
        SCC s(g);
        for (int i = 0; i < sz(ans); i++) {
            int x = s.bel[i * 2], y = s.bel[i * 2 + 1];
            if (x == y) return false;
            ans[i] = x < y;
        }
        return true;
    }
};

// Undirected, handles parallel edges. bridge[i] uses input edge order.
struct Lowlink {
    vector<vector<pii>> g;
    vi tin, low, cut, bridge, bel;
    int timer = 0, cnt = 0;

    Lowlink(int n, const vector<pii> &e) : g(n), tin(n), low(n), cut(n), bridge(sz(e)), bel(n, -1) {
        for (int i = 0; i < sz(e); i++) {
            auto [u, v] = e[i];
            g[u].emplace_back(v, i);
            g[v].emplace_back(u, i);
        }
        vi fa(n, -1), pe(n, -1), cur(n), ch(n), st;
        for (int s = 0; s < n; s++)
            if (!tin[s]) {
                st.push_back(s);
                tin[s] = low[s] = ++timer;
                while (!st.empty()) {
                    int u = st.back();
                    if (cur[u] < sz(g[u])) {
                        auto [v, i] = g[u][cur[u]++];
                        if (i == pe[u]) continue;
                        if (tin[v])
                            ckmin(low[u], tin[v]);
                        else {
                            fa[v] = u;
                            pe[v] = i;
                            ch[u]++;
                            tin[v] = low[v] = ++timer;
                            st.push_back(v);
                        }
                    } else {
                        st.pop_back();
                        int p = fa[u];
                        if (p < 0) {
                            cut[u] = ch[u] > 1;
                            continue;
                        }
                        ckmin(low[p], low[u]);
                        if (low[u] > tin[p]) bridge[pe[u]] = 1;
                        if (low[u] >= tin[p] && fa[p] >= 0) cut[p] = 1;
                    }
                }
            }
        for (int s = 0; s < n; s++)
            if (bel[s] < 0) {
                st.push_back(s);
                bel[s] = cnt;
                while (!st.empty()) {
                    int u = st.back();
                    st.pop_back();
                    for (auto [v, i] : g[u])
                        if (!bridge[i] && bel[v] < 0) bel[v] = cnt, st.push_back(v);
                }
                cnt++;
            }
    }
};

struct Matching {
    Graph g;
    vi L, R, d, cur;
    int lim;

    Matching(int n, int m) : g(n), L(n, -1), R(m, -1), d(n), cur(n) {}

    void add(int u, int v) { g[u].push_back(v); }

    bool bfs() {
        vi q;
        lim = INT_MAX;
        fill(d.begin(), d.end(), -1);
        fill(cur.begin(), cur.end(), 0);
        for (int i = 0; i < sz(L); i++)
            if (L[i] < 0) d[i] = 0, q.push_back(i);
        for (int i = 0; i < sz(q); i++) {
            int u = q[i];
            if (d[u] >= lim) continue;
            for (int v : g[u]) {
                int w = R[v];
                if (w < 0)
                    lim = d[u] + 1;
                else if (d[w] < 0)
                    d[w] = d[u] + 1, q.push_back(w);
            }
        }
        return lim < INT_MAX;
    }

    bool dfs(int u) {
        for (int &i = cur[u]; i < sz(g[u]); i++) {
            int v = g[u][i], w = R[v];
            if (w < 0 ? d[u] + 1 == lim : d[w] == d[u] + 1 && dfs(w)) {
                L[u] = v;
                R[v] = u;
                return true;
            }
        }
        d[u] = -1;
        return false;
    }

    int run() {
        while (bfs())
            for (int i = 0; i < sz(L); i++)
                if (L[i] < 0) dfs(i);
        return sz(L) - count(L.begin(), L.end(), -1);
    }
};
} // graph

// ===== [08] flow =====
namespace flow {
struct Dinic {
    struct E {
        int v;
        ll cap;
    };

    vector<E> e;
    vector<vi> g;
    vi d, cur;

    explicit Dinic(int n) : g(n), d(n), cur(n) {}

    int add(int u, int v, ll cap) {
        int i = sz(e);
        g[u].push_back(i);
        g[v].push_back(i ^ 1);
        e.push_back({v, cap});
        e.push_back({u, 0});
        return i;
    }

    bool bfs(int s, int t) {
        fill(d.begin(), d.end(), -1);
        d[s] = 0;
        vi q{s};
        for (int j = 0; j < sz(q); j++) {
            int u = q[j];
            for (int i : g[u]) {
                auto [v, c] = e[i];
                if (c && d[v] < 0) d[v] = d[u] + 1, q.push_back(v);
            }
        }
        return d[t] >= 0;
    }

    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        ll ans = 0;
        for (int &j = cur[u]; j < sz(g[u]); j++) {
            int i = g[u][j];
            auto [v, c] = e[i];
            if (!c || d[v] != d[u] + 1) continue;
            ll x = dfs(v, t, min(c, f - ans));
            e[i].cap -= x;
            e[i ^ 1].cap += x;
            ans += x;
            if (ans == f) break;
        }
        return ans;
    }

    ll run(int s, int t, ll limit = INF) {
        assert(s != t);
        ll ans = 0;
        while (ans < limit && bfs(s, t)) {
            fill(cur.begin(), cur.end(), 0);
            ans += dfs(s, t, limit - ans);
        }
        return ans;
    }
};

struct MCMF {
    struct E {
        int v;
        ll cap, cost;
    };

    vector<E> e;
    vector<vi> g;

    explicit MCMF(int n) : g(n) {}

    int add(int u, int v, ll cap, ll cost) {
        int i = sz(e);
        g[u].push_back(i);
        g[v].push_back(i ^ 1);
        e.push_back({v, cap, cost});
        e.push_back({u, 0, -cost});
        return i;
    }

    // Initial potentials via SPFA if needed. No negative cost cycles.
    pair<ll, i128> run(int s, int t, ll limit = INF) {
        assert(s != t);
        int n = sz(g);
        vector<ll> h(n), d(n);
        vi pre(n);
        if (any_of(e.begin(), e.end(), [](E a) { return a.cap && a.cost < 0; })) {
            vi in(n);
            queue<int> q;
            q.push(s);
            in[s] = 1;
            fill(h.begin(), h.end(), INF);
            h[s] = 0;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                in[u] = 0;
                for (int i : g[u]) {
                    auto [v, c, w] = e[i];
                    if (c && ckmin(h[v], h[u] + w) && !in[v]) in[v] = 1, q.push(v);
                }
            }
            for (ll &x : h)
                if (x == INF) x = 0;
        }
        ll f = 0;
        i128 cost = 0;
        while (f < limit) {
            using Q = pair<ll, int>;
            priority_queue<Q, vector<Q>, greater<Q>> q;
            fill(d.begin(), d.end(), INF);
            d[s] = 0;
            q.emplace(0, s);
            while (!q.empty()) {
                auto [du, u] = q.top();
                q.pop();
                if (d[u] != du) continue;
                for (int i : g[u]) {
                    auto [v, c, w] = e[i];
                    if (c && ckmin(d[v], du + w + h[u] - h[v])) pre[v] = i, q.emplace(d[v], v);
                }
            }
            if (d[t] == INF) break;
            for (int i = 0; i < n; i++)
                if (d[i] != INF) h[i] += d[i];
            ll x = limit - f;
            for (int v = t; v != s; v = e[pre[v] ^ 1].v) ckmin(x, e[pre[v]].cap);
            for (int v = t; v != s; v = e[pre[v] ^ 1].v) {
                int i = pre[v];
                e[i].cap -= x;
                e[i ^ 1].cap += x;
            }
            f += x;
            cost += i128(x) * (h[t] - h[s]);
        }
        return {f, cost};
    }
};
} // flow

// ===== [09] str =====
namespace str {
template <class S> vi pi(const S &s) {
    vi p(sz(s));
    for (int i = 1; i < sz(s); i++) {
        int j = p[i - 1];
        while (j && s[i] != s[j]) j = p[j - 1];
        p[i] = j + (s[i] == s[j]);
    }
    return p;
}

template <class S> vi kmp(const S &s, const S &t) {
    assert(sz(t));
    vi p = pi(t), ans;
    for (int i = 0, j = 0; i < sz(s); i++) {
        while (j && s[i] != t[j]) j = p[j - 1];
        if (s[i] == t[j]) j++;
        if (j == sz(t)) ans.push_back(i + 1 - j), j = p[j - 1];
    }
    return ans;
}

template <class S> vi z(const S &s) {
    int n = sz(s);
    vi a(n);
    if (n) a[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) a[i] = min(r - i, a[i - l]);
        while (i + a[i] < n && s[a[i]] == s[i + a[i]]) a[i]++;
        if (i + a[i] > r) l = i, r = i + a[i];
    }
    return a;
}

inline pair<vi, vi> manacher(const string &s) {
    int n = sz(s);
    vi a(n), b(n);
    for (int t = 0; t < 2; t++) {
        vi &d = t ? b : a;
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = i > r ? 1 - t : min(d[l + r - i + t], r - i + 1);
            while (i - k - t >= 0 && i + k < n && s[i - k - t] == s[i + k]) k++;
            d[i] = k;
            if (i + k - 1 > r) l = i - k + 1 - t, r = i + k - 1;
        }
    }
    return {a, b};
}

struct Hash {
    inline static const ull base = (rng() >> 2) | 257ULL;
    vector<ull> h, p;

    explicit Hash(const string &s) : h(sz(s) + 1), p(sz(s) + 1, 1) {
        for (int i = 0; i < sz(s); i++) {
            h[i + 1] = h[i] * base + (unsigned char)s[i] + 1;
            p[i + 1] = p[i] * base;
        }
    }

    ull get(int l, int r) const { return h[r] - h[l] * p[r - l]; }
};

struct SA {
    vi sa, rk, height;

    explicit SA(const string &s) {
        int n = sz(s) + 1;
        sa.resize(n);
        rk.resize(n);
        vi cnt(max(n, 257)), t(n), y(n);
        for (int i = 0; i < n - 1; i++) rk[i] = (unsigned char)s[i] + 1;
        for (int x : rk) cnt[x]++;
        partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[i]]] = i;
        for (int h = 1; h < n; h *= 2) {
            fill(cnt.begin(), cnt.end(), 0);
            for (int i = 0; i < n; i++) {
                t[i] = (sa[i] - h + n) % n;
                cnt[rk[t[i]]]++;
            }
            partial_sum(cnt.begin(), cnt.end(), cnt.begin());
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[t[i]]]] = t[i];
            y[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                int u = sa[i - 1], v = sa[i];
                y[v] = y[u] + (rk[u] != rk[v] || rk[(u + h) % n] != rk[(v + h) % n]);
            }
            rk.swap(y);
            if (rk[sa.back()] == n - 1) break;
        }
        sa.erase(sa.begin());
        n--;
        rk.resize(n);
        height.resize(n);
        for (int i = 0; i < n; i++) rk[sa[i]] = i;
        for (int i = 0, k = 0; i < n; i++) {
            if (!rk[i]) {
                k = 0;
                continue;
            }
            int j = sa[rk[i] - 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            height[rk[i]] = k;
            if (k) k--;
        }
    }
};

struct AC {
    vector<array<int, 26>> go{{}};
    vi fail{0}, order;

    int add(const string &s) {
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            if (!go[u][x]) {
                go[u][x] = sz(go);
                go.emplace_back();
                fail.push_back(0);
            }
            u = go[u][x];
        }
        return u;
    }

    void build() {
        for (int v : go[0])
            if (v) order.push_back(v);
        for (int i = 0; i < sz(order); i++) {
            int u = order[i];
            for (int x = 0; x < 26; x++) {
                int &v = go[u][x];
                int f = go[fail[u]][x];
                if (v)
                    fail[v] = f, order.push_back(v);
                else
                    v = f;
            }
        }
    }

    vi count(const string &s) const {
        vi a(sz(go));
        int u = 0;
        for (char c : s) u = go[u][c - 'a'], a[u]++;
        for (int i = sz(order) - 1; i >= 0; i--) a[fail[order[i]]] += a[order[i]];
        return a;
    }
};

struct SAM {
    struct Node {
        int link = -1, len = 0, occ = 0;
        array<int, 26> go{};
    };

    vector<Node> t;
    int last = 0;

    explicit SAM(const string &s) {
        t.reserve(2 * sz(s) + 1);
        t.emplace_back();
        for (char c : s) extend(c - 'a');
        vi cnt(sz(s) + 1), ord(sz(t));
        for (auto &a : t) cnt[a.len]++;
        partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for (int i = 0; i < sz(t); i++) ord[--cnt[t[i].len]] = i;
        for (int i = sz(t) - 1; i > 0; i--) {
            int v = ord[i];
            t[t[v].link].occ += t[v].occ;
        }
    }

    int find(const string &s) const {
        int u = 0;
        for (char c : s) {
            u = t[u].go[c - 'a'];
            if (!u) return -1;
        }
        return u;
    }

  private:
    void extend(int x) {
        int p = last, u = sz(t);
        t.emplace_back();
        last = u;
        t[u].len = t[p].len + 1;
        t[u].occ = 1;
        while (p >= 0 && !t[p].go[x]) t[p].go[x] = u, p = t[p].link;
        if (p < 0) {
            t[u].link = 0;
            return;
        }
        int q = t[p].go[x];
        if (t[q].len == t[p].len + 1) {
            t[u].link = q;
            return;
        }
        int c = sz(t);
        t.push_back(t[q]);
        t[c].len = t[p].len + 1;
        t[c].occ = 0;
        while (p >= 0 && t[p].go[x] == q) t[p].go[x] = c, p = t[p].link;
        t[q].link = t[u].link = c;
    }
};
} // str

// ===== [10] geo =====
namespace geo {
constexpr ld EPS = 1e-12L;
const ld PI = acosl(-1);

inline int sgn(ld x) {
    return (x > EPS) - (x < -EPS);
}

struct IP {
    ll x, y;
};

inline i128 orient(IP a, IP b, IP c) {
    return (i128(b.x) - a.x) * (i128(c.y) - a.y) - (i128(b.y) - a.y) * (i128(c.x) - a.x);
}

struct P {
    ld x = 0, y = 0;

    P operator+(P b) const { return {x + b.x, y + b.y}; }

    P operator-(P b) const { return {x - b.x, y - b.y}; }

    P operator*(ld k) const { return {x * k, y * k}; }

    P operator/(ld k) const { return {x / k, y / k}; }

    bool operator<(P b) const { return x != b.x ? x < b.x : y < b.y; }

    bool operator==(P b) const { return x == b.x && y == b.y; }
};

using Polygon = vector<P>;

inline ld dot(P a, P b) {
    return a.x * b.x + a.y * b.y;
}

inline ld cross(P a, P b) {
    return a.x * b.y - a.y * b.x;
}

inline ld cross(P a, P b, P c) {
    return cross(b - a, c - a);
}

inline ld norm2(P a) {
    return dot(a, a);
}

inline ld len(P a) {
    return sqrtl(norm2(a));
}

inline ld dist(P a, P b) {
    return len(a - b);
}

inline P perp(P a) {
    return {-a.y, a.x};
}

inline P rot(P a, ld t) {
    return a * cosl(t) + perp(a) * sinl(t);
}

inline bool on(P p, P a, P b) {
    return !sgn(cross(a, b, p)) && p.x >= min(a.x, b.x) - EPS && p.x <= max(a.x, b.x) + EPS &&
           p.y >= min(a.y, b.y) - EPS && p.y <= max(a.y, b.y) + EPS;
}

inline bool intersect(P a, P b, P c, P d) {
    if (on(a, c, d) || on(b, c, d) || on(c, a, b) || on(d, a, b)) return true;
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 &&
           sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}

inline optional<P> line(P a, P b, P c, P d) {
    ld det = cross(b - a, d - c);
    if (!sgn(det)) return nullopt;
    return a + (b - a) * (cross(c - a, d - c) / det);
}

inline P proj(P p, P a, P b) {
    P u = b - a;
    return a == b ? a : a + u * (dot(p - a, u) / norm2(u));
}

inline ld segDist(P p, P a, P b) {
    if (a == b) return dist(p, a);
    P u = b - a;
    return dist(p, a + u * clamp(dot(p - a, u) / norm2(u), 0.L, 1.L));
}

inline ld area(const Polygon &p) {
    ld ans = 0;
    for (int i = 1; i + 1 < sz(p); i++) ans += cross(p[0], p[i], p[i + 1]);
    return ans / 2;
}

// -1 outside, 0 boundary, 1 inside
inline int inside(const Polygon &p, P q) {
    int w = 0;
    for (int i = 0; i < sz(p); i++) {
        P a = p[i], b = p[(i + 1) % sz(p)];
        if (on(q, a, b)) return 0;
        int s = sgn(cross(a, b, q));
        if (a.y <= q.y && q.y < b.y && s > 0) w++;
        if (b.y <= q.y && q.y < a.y && s < 0) w--;
    }
    return w ? 1 : -1;
}

inline Polygon hull(Polygon p) {
    uniq(p);
    if (sz(p) < 3) return p;
    Polygon h;
    for (int pass = 0; pass < 2; pass++) {
        int start = sz(h);
        for (P q : p) {
            while (sz(h) >= start + 2 && sgn(cross(h[sz(h) - 2], h.back(), q)) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}

// Strict CCW convex hull
inline int inConvex(const Polygon &p, P q) {
    int n = sz(p);
    if (n < 3) return inside(p, q);
    int a = sgn(cross(p[0], p[1], q)), b = sgn(cross(p[0], p.back(), q));
    if (a < 0 || b > 0) return -1;
    if (!a) return on(q, p[0], p[1]) ? 0 : -1;
    if (!b) return on(q, p[0], p.back()) ? 0 : -1;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (cross(p[0], p[m], q) >= 0)
            l = m;
        else
            r = m;
    }
    return sgn(cross(p[l], p[r], q));
}

inline ld diameter2(const Polygon &p) {
    int n = sz(p);
    if (n <= 1) return 0;
    if (n == 2) return norm2(p[1] - p[0]);
    ld ans = 0;
    for (int i = 0, j = 1; i < n; i++) {
        int k = (i + 1) % n;
        auto f = [&](int v) { return cross(p[i], p[k], p[v]); };
        while (f((j + 1) % n) > f(j)) j = (j + 1) % n;
        ans = max({ans, norm2(p[i] - p[j]), norm2(p[k] - p[j])});
    }
    return ans;
}

// Keep the closed left half-plane of a -> b.
inline Polygon clip(const Polygon &p, P a, P b) {
    Polygon res;
    for (int i = 0; i < sz(p); i++) {
        P u = p[i], v = p[(i + 1) % sz(p)];
        ld x = cross(a, b, u), y = cross(a, b, v);
        if (sgn(x) >= 0) res.push_back(u);
        if (sgn(x) * sgn(y) < 0) res.push_back(u + (v - u) * (x / (x - y)));
    }
    return res;
}

struct Line {
    P a, b;
};

inline Polygon hpi(const vector<Line> &lines, ld bound) {
    Polygon p{{-bound, -bound}, {bound, -bound}, {bound, bound}, {-bound, bound}};
    for (auto l : lines) {
        p = clip(p, l.a, l.b);
        if (p.empty()) break;
    }
    return p;
}

// O(n log n), bounded by [-B,B]^2. Only for positive-area intersections.
inline Polygon fastHpi(vector<Line> a, ld B) {
    Polygon box{{-B, -B}, {B, -B}, {B, B}, {-B, B}};
    for (int i = 0; i < 4; i++) a.push_back({box[i], box[(i + 1) % 4]});

    struct H {
        P p, d;
        ld ang;
    };

    vector<H> v;
    for (auto l : a) {
        P d = l.b - l.a;
        assert(len(d) > 0);
        d = d / len(d);
        ld t = atan2l(d.y, d.x);
        if (t < 0) t += 2 * PI;
        v.push_back({l.a, d, t});
    }
    sort(v.begin(), v.end(), [](const H &x, const H &y) { return x.ang < y.ang; });
    auto out = [](const H &h, P p) { return cross(h.d, p - h.p) < -EPS; };
    auto same = [](const H &x, const H &y) { return !sgn(cross(x.d, y.d)) && dot(x.d, y.d) > 0; };
    auto meet = [](const H &x, const H &y) {
        return x.p + x.d * (cross(y.p - x.p, y.d) / cross(x.d, y.d));
    };
    vector<H> b;
    for (auto h : v) {
        if (b.empty() || !same(h, b.back()))
            b.push_back(h);
        else if (out(h, b.back().p))
            b.back() = h;
    }
    if (sz(b) > 1 && same(b.front(), b.back())) {
        if (out(b.back(), b.front().p)) b.front() = b.back();
        b.pop_back();
    }
    deque<H> q;
    for (auto h : b) {
        while (sz(q) > 1 && out(h, meet(q[sz(q) - 2], q.back()))) q.pop_back();
        while (sz(q) > 1 && out(h, meet(q[0], q[1]))) q.pop_front();
        if (!q.empty() && !sgn(cross(q.back().d, h.d))) return {};
        q.push_back(h);
    }
    while (sz(q) > 2 && out(q[0], meet(q[sz(q) - 2], q.back()))) q.pop_back();
    while (sz(q) > 2 && out(q.back(), meet(q[0], q[1]))) q.pop_front();
    if (sz(q) < 3 || !sgn(cross(q.front().d, q.back().d))) return {};
    Polygon p;
    for (int i = 0; i < sz(q); i++) p.push_back(meet(q[i], q[(i + 1) % sz(q)]));
    if (area(p) <= EPS) return {};
    return p;
}

struct Circle {
    P o;
    ld r;
};

inline vector<P> lineCircle(P a, P b, Circle c) {
    assert(!(a == b));
    P p = proj(c.o, a, b);
    ld h = c.r * c.r - norm2(p - c.o);
    if (sgn(h) < 0) return {};
    if (!sgn(h)) return {p};
    P v = (b - a) * (sqrtl(h) / len(b - a));
    return {p - v, p + v};
}

// nullopt: coincident positive-radius circles
inline optional<Polygon> circles(Circle a, Circle b) {
    P u = b.o - a.o;
    ld d = len(u);
    if (!sgn(d)) {
        if (sgn(a.r - b.r)) return Polygon{};
        if (!sgn(a.r)) return Polygon{a.o};
        return nullopt;
    }
    if (sgn(d - a.r - b.r) > 0 || sgn(d - fabsl(a.r - b.r)) < 0) return Polygon{};
    ld x = ((a.r - b.r) * (a.r + b.r) / d + d) / 2;
    P p = a.o + u * (x / d);
    if (!sgn(d - a.r - b.r) || !sgn(d - fabsl(a.r - b.r))) return Polygon{p};
    P v = perp(u) * (sqrtl(max(0.L, a.r * a.r - x * x)) / d);
    return Polygon{p - v, p + v};
}

inline optional<Circle> circum(P a, P b, P c) {
    P u = b - a, v = c - a;
    ld d = 2 * cross(u, v);
    if (!d) return nullopt;
    P o = a + (perp(u) * norm2(v) - perp(v) * norm2(u)) / d;
    return Circle{o, dist(a, o)};
}

inline Circle disk(P a, P b) {
    return {(a + b) / 2, dist(a, b) / 2};
}

inline Circle mec(Polygon p) {
    assert(!p.empty());
    shuffle(p.begin(), p.end(), rng);
    Circle c{p[0], 0};
    auto outside = [&](P q) { return dist(q, c.o) > c.r + EPS; };
    for (int i = 1; i < sz(p); i++)
        if (outside(p[i])) {
            c = {p[i], 0};
            for (int j = 0; j < i; j++)
                if (outside(p[j])) {
                    c = disk(p[i], p[j]);
                    for (int k = 0; k < j; k++)
                        if (outside(p[k])) {
                            auto z = circum(p[i], p[j], p[k]);
                            if (z)
                                c = *z;
                            else
                                for (Circle t : {disk(p[i], p[k]), disk(p[j], p[k])})
                                    if (t.r > c.r) c = t;
                        }
                }
        }
    return c;
}
} // geo

// ===== [11] solve =====

using ll = long long;

constexpr int N = 2e6 + 5;

array<int, N> c, c2;
int t, n;
array<vector<int>, N> G;
array<int, N> p;
array<ll, N> x, y;
array<int, N> deg;
array<vector<int>, N> dv;
array<int, N> tm;
array<bool, N> isin;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    while (t--)
    {
    	cin >> n;
    	ll ans = 0;
    	for (int i = 1; i <= n; i++)
    	{
    		isin[i] = 0;
    		deg[i] = 0;
    		p[i] = i;
    		cin >> c[i];
    		if (c[i] > 0)
    		{
    			x[i] = 0, y[i] = c[i];
			}
			else
			{
				x[i] = -c[i], y[i] = 0;
			}
		}
		for (int i = 1; i <= n; i++)
		{
			c2[i] = 0;
			G[i].clear();
		}
		for (int i = 1; i < n; i++)
		{
			int u, v;
			cin >> u >> v;
			G[u].emplace_back(v), G[v].emplace_back(u);
			deg[u]++, deg[v]++;
		}
		priority_queue<tuple<int, int, int>> q;
		for (int i = 1; i <= n; i++)
		{
			for (auto &j : G[i])
			{
				c2[i] += (x[j] > x[i]) + (y[j] > y[i]);
			}
			if (c2[i] >= 2) q.emplace(make_tuple(-x[i], -y[i], i)), isin[i] = 1;
		}
		while (q.size())
		{
			auto [a, b, u] = q.top();
			q.pop();
			isin[u] = 0;
			for (auto &j : G[u])
			{
				c2[j] -= (x[u] > x[j]) + (y[u] > y[j]);
			}
			ll l = 0, r = (ll)1e18, res = -1;
			int i = u; 
			while (l <= r)
			{
				ll mid = l + r >> 1;
				// op mid times
				ll vx = x[i] + mid, vy = y[i] + mid;
				__int128_t da = 0, db = 0;
				for (auto &j : G[i])
				{
					da += min(vx, x[j]) + min(vy, y[j]);
					db += min(vx + 1, x[j]) + min(vy + 1, y[j]);
				}
				if (db - da >= 2) res = mid, l = mid + 1;
				else r = mid - 1;
			}
			x[i] += res + 1, y[i] += res + 1;
			c2[u] = 0;
			for (auto &j : G[u])
			{
				c2[u] += (x[j] > x[u]) + (y[j] > y[u]);
			}
			for (auto &j : G[u])
			{
				c2[j] += (x[u] > x[j]) + (y[u] > y[j]);
				if (c2[j] >= 2)
				{
					if (!isin[j]) q.emplace(-x[j], -y[j], j);
				}
			}
		}
		for (int i = 1; i <= n; i++) ans += x[i] + y[i];
		for (int i = 1; i <= n; i++)
		{
			for (auto &j : G[i])
			{
				if (j > i) ans -= min(x[i], x[j]) + min(y[i], y[j]);
			}
		}
		cout << ans << "\n";
	}
    return 0;
}