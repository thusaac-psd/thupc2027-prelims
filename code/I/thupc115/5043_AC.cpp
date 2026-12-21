#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// const int mod = 1000000007;
const int mod = 998244353;
#define dIO_USE_BUFFER
struct IO
{
#ifdef dIO_USE_BUFFER
    const static int BUFSIZE = 1 << 20;
    char ibuf[BUFSIZE], obuf[BUFSIZE], *p1, *p2, *pp;
    inline int getchar()
    {
        return (p1 == p2 && (p2 = (p1 = ibuf) + fread(ibuf, 1, BUFSIZE, stdin), p1 == p2)
                    ? EOF
                    : *p1++);
    }
    inline int putchar(char x)
    {
        return ((pp - obuf == BUFSIZE && (fwrite(obuf, 1, BUFSIZE, stdout), pp = obuf)),
                *pp = x,
                pp++),
               x;
    }
    inline IO &flush()
    {
        return fwrite(obuf, 1, pp - obuf, stdout), pp = obuf, fflush(stdout), *this;
    }
    IO() { p1 = p2 = ibuf, pp = obuf; }
    ~IO() { flush(); }
#else
    int (*getchar)() = &::getchar;
    int (*putchar)(int) = &::putchar;
    inline IO &flush() { return fflush(stdout), *this; }
#endif
    string _sep = " ";
    int k = 2;
    template <typename Tp,
              typename enable_if<is_integral<Tp>::value || is_same<Tp, __int128_t>::value>::type * = nullptr>
    inline int read(Tp &s)
    {
        int f = 1, ch = getchar();
        s = 0;
        while (!isdigit(ch) && ch != EOF)
            f = (ch == '-' ? -1 : 1), ch = getchar();
        if (ch == EOF)
            return false;
        while (ch == '0')
            ch = getchar();
        while (isdigit(ch))
            s = s * 10 + (ch ^ 48), ch = getchar();
        s *= f;
        return true;
    }
    template <typename Tp,
              typename enable_if<is_floating_point<Tp>::value>::type * = nullptr>
    inline int read(Tp &s)
    {
        int f = 1, ch = getchar();
        s = 0;
        while (!isdigit(ch) && ch != '.' && ch != EOF)
            f = (ch == '-' ? -1 : 1), ch = getchar();
        if (ch == EOF)
            return false;
        while (isdigit(ch))
            s = s * 10 + (ch ^ 48), ch = getchar();
        if (ch == '.')
        {
            Tp eps = 0.1;
            ch = getchar();
            while (isdigit(ch))
                s = s + (ch ^ 48) * eps, ch = getchar(), eps /= 10;
        }
        s *= f;
        return true;
    }
    inline int read(char &ch)
    {
        ch = getchar();
        while (isspace(ch) && ch != EOF)
            ch = getchar();
        return ch != EOF;
    }
    inline int read(char *c)
    {
        char ch = getchar(), *s = c;
        while (isspace(ch) && ch != EOF)
            ch = getchar();
        while (!isspace(ch) && ch != EOF)
            *(c++) = ch, ch = getchar();
        *c = '\0';
        return s != c;
    }
    inline int read(string &s)
    {
        s.clear();
        char ch = getchar();
        while (isspace(ch) && ch != EOF)
            ch = getchar();
        while (!isspace(ch) && ch != EOF)
            s += ch, ch = getchar();
        return s.size() > 0;
    }
    template <typename Tp = int>
    inline Tp read()
    {
        Tp x;
        read(x);
        return x;
    }
    template <typename Tp, typename... Ts>
    inline int read(Tp &x, Ts &...val)
    {
        return read(x) && read(val...);
    }
    inline int getline(char *c, const char &ed = '\n')
    {
        char ch = getchar(), *s = c;
        while (ch != ed && ch != EOF)
            *(c++) = ch, ch = getchar();
        *c = '\0';
        return s != c;
    }
    inline int getline(string &s, const char &ed = '\n')
    {
        s.clear();
        char ch = getchar();
        while (ch != ed && ch != EOF)
            s += ch, ch = getchar();
        return s.size() > 0;
    }
    template <typename Tp,
              typename enable_if<is_integral<Tp>::value || is_same<Tp, __int128_t>::value>::type * = nullptr>
    inline IO &write(Tp x)
    {
        if (x < 0)
            putchar('-'), x = -x;
        static char sta[41];
        int top = 0;
        do
            sta[top++] = x % 10 ^ 48, x /= 10;
        while (x);
        while (top)
            putchar(sta[--top]);
        return *this;
    }
    inline IO &write(const string &str)
    {
        for (char ch : str)
            putchar(ch);
        return *this;
    }
    inline IO &write(const char *str)
    {
        while (*str != '\0')
            putchar(*(str++));
        return *this;
    }
    inline IO &write(char *str) { return write((const char *)str); }
    inline IO &write(const char &ch) { return putchar(ch), *this; }
    template <typename Tp,
              typename enable_if<is_floating_point<Tp>::value>::type * = nullptr>
    inline IO &write(Tp x)
    {
        if (x > 4e18 || x < -4e18)
        {
            write("[Floating point overflow]");
            throw;
        }
        if (x < 0)
            putchar('-'), x = -x;
        const static long long pow10[] = {1,
                                          10,
                                          100,
                                          1000,
                                          10000,
                                          100000,
                                          1000000,
                                          10000000,
                                          100000000,
                                          1000000000,
                                          10000000000,
                                          100000000000,
                                          1000000000000,
                                          10000000000000,
                                          100000000000000,
                                          1000000000000000,
                                          10000000000000000,
                                          100000000000000000,
                                          100000000000000000,
                                          100000000000000000};
        const auto &n = pow10[k];
        long long whole = x;
        double tmp = (x - whole) * n;
        long long frac = tmp;
        double diff = tmp - frac;
        if (diff > 0.5)
        {
            ++frac;
            if (frac >= n)
                frac = 0, ++whole;
        }
        else if (diff == 0.5 && ((frac == 0U) || (frac & 1U)))
            ++frac;
        write(whole);
        if (k == 0U)
        {
            diff = x - whole;
            if ((!(diff < 0.5) || (diff > 0.5)) && (whole & 1))
                ++whole;
        }
        else
        {
            putchar('.');
            static char sta[21];
            int count = k, top = 0;
            while (frac)
            {
                sta[top++] = frac % 10 ^ 48;
                frac /= 10, count--;
            }
            while (count--)
                putchar('0');
            while (top)
                putchar(sta[--top]);
        }
        return *this;
    }
    template <typename Tp, typename... Ts>
    inline IO &write(Tp x, Ts... val)
    {
        return write(x), write(_sep), write(val...), *this;
    }
    template <typename... Ts>
    inline IO &writeln(Ts... val)
    {
        return write(val...), putchar('\n'), *this;
    }
    template <typename... Ts>
    inline IO &writesp(Ts... val)
    {
        return write(val...), putchar(' '), *this;
    }
    inline IO &writeln(void) { return putchar('\n'), *this; }
    inline IO &sep(const string &s = " ") { return _sep = s, *this; }
    inline IO &prec(const int &K = 2) { return k = K, *this; }
} io;
inline ll modpow(ll a, ll b)
{
    ll res = 1;
    while (b)
    {
        if (b & 1)
        {
            res = res * a % mod;
        }
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
struct cmb
{
    vector<ll> fac, ifac;
    cmb(int n = 0) { init(n); }
    void init(int n)
    {
        fac.assign(n + 1, 1);
        ifac.assign(n + 1, 1);
        for (int i = 1; i <= n; ++i)
            fac[i] = fac[i - 1] * i % mod;
        ifac[n] = modpow(fac[n], mod - 2);
        for (int i = n; i >= 1; --i)
            ifac[i - 1] = ifac[i] * i % mod;
    }
    ll C(int n, int k) const
    {
        if (k < 0 || k > n)
            return 0;
        return fac[n] * ifac[k] % mod * ifac[n - k] % mod;
    }
    ll qfac(int n)
    {
        return fac[n];
    }
    ll qinvf(int n)
    {
        return ifac[n];
    }
};
namespace seg
{

    // ZKW 线段树：区间加、区间和、单点加/改、单点查询
    // 使用 0-index，区间均为 [l, r)
    template <class T = ll>
    struct ZKW
    {
        int n, N, lg;
        vector<T> sum, tag;
        vector<int> len;
        ZKW() {}
        ZKW(int _n) { init(_n); }
        void init(int _n)
        {
            n = _n;
            N = 1;
            lg = 0;
            while (N < n)
                N <<= 1, ++lg;
            sum.assign(N << 1, 0);
            tag.assign(N << 1, 0);
            len.assign(N << 1, 0);
            for (int i = N; i < N + N; ++i)
                len[i] = 1;
            for (int i = N - 1; i; --i)
                len[i] = len[i << 1] + len[i << 1 | 1];
        }
        void build(const vector<T> &a)
        {
            init((int)a.size());
            for (int i = 0; i < n; ++i)
                sum[N + i] = a[i];
            for (int i = N - 1; i; --i)
                sum[i] = sum[i << 1] + sum[i << 1 | 1];
        }
        void apply(int p, T v)
        {
            sum[p] += v * len[p];
            if (p < N)
                tag[p] += v;
        }
        void push(int p)
        {
            if (tag[p])
            {
                apply(p << 1, tag[p]);
                apply(p << 1 | 1, tag[p]);
                tag[p] = 0;
            }
        }
        void pull(int p)
        {
            sum[p] = sum[p << 1] + sum[p << 1 | 1] + tag[p] * len[p];
        }
        void add(int l, int r, T v)
        {
            if (l >= r)
                return;
            l += N, r += N;
            int l0 = l, r0 = r - 1;
            for (int i = lg; i >= 1; --i)
            {
                if (((l0 >> i) << i) != l0)
                    push(l0 >> i);
                if (((r0 >> i) << i) != r0)
                    push(r0 >> i);
            }
            int L = l, R = r;
            while (L < R)
            {
                if (L & 1)
                    apply(++l, v);
                if (R & 1)
                    apply(--R, v);
                L >>= 1, R >>= 1;
            }
            for (int i = 1; i <= lg; ++i)
            {
                if (((l0 >> i) << i) != l0)
                    pull(l0 >> i);
                if (((r0 >> i) << i) != r0)
                    pull(r0 >> i);
            }
        }
        T query(int l, int r)
        {
            l += N, r += N;
            int l0 = l, r0 = r - 1;
            for (int i = lg; i >= 1; --i)
            {
                if (((l0 >> i) << i) != l0)
                    push(l0 >> i);
                if (((r0 >> i) << i) != r0)
                    push(r0 >> i);
            }
            T res = 0;
            while (l < r)
            {
                if (l & 1)
                    res += sum[++l];
                if (r & 1)
                    res += sum[--r];
                l >>= 1, r >>= 1;
            }
            return res;
        }
        T ptq(int p) { return query(p, p + 1); }
        void pta(int p, T v) { add(p, p + 1, v); }
        void pss(int p, T v) { add(p, p + 1, v - ptq(p)); }
    };
    // ZKW 线段树：单点改，区间最小值 / 最大值
    // MIN = true 时维护最小值，MIN = false 时维护最大值
    // 使用 0-index，区间均为 [l, r)
    template <class T = ll, bool MIN = true>
    struct zkwv
    {
        int n, N;
        T e;
        vector<T> t;
        static T op(T a, T b)
        {
            return MIN ? min(a, b) : max(a, b);
        }
        void init(int _n, T _e)
        {
            n = _n;
            e = _e;
            N = 1;
            while (N < n)
                N <<= 1;
            t.assign(N << 1, e);
        }
        void build(const vector<T> &a, T _e)
        {
            init((int)a.size(), _e);
            for (int i = 0; i < n; ++i)
                t[N + i] = a[i];
            for (int i = N - 1; i; --i)
                t[i] = op(t[i << 1], t[i << 1 | 1]);
        }
        void pss(int p, T v)
        {
            p += N;
            t[p] = v;
            for (p >>= 1; p; p >>= 1)
                t[p] = op(t[p << 1], t[p << 1 | 1]);
        }
        T query(int l, int r) const
        {
            T res = e;
            l += N, r += N;
            while (l < r)
            {
                if (l & 1)
                    res = op(res, t[++l]);
                if (r & 1)
                    res = op(res, t[--r]);
                l >>= 1, r >>= 1;
            }
            return res;
        }
    };
    // Segment Tree Beats
    // 1. radd(l, r, x)  区间加
    // 2. chmin(l, r, x) 区间 a[i] = min(a[i], x)
    // 3. chmax(l, r, x) 区间 a[i] = max(a[i], x)
    // 4. qsum(l, r)      区间和
    // 5. qmax(l, r)      区间最大值
    // 6. qmin(l, r)      区间最小值
    // 使用 0-index，区间均为 [l, r)
    struct segtb
    {
        static constexpr ll INF = (1LL << 60);

        int n;
        vector<ll> sum;
        vector<ll> mx1, mx2, mn1, mn2;
        vector<int> mxc, mnc;
        vector<ll> lz;
        segtb() {}
        segtb(const vector<ll> &a) { init(a); }
        void init(const vector<ll> &a)
        {
            n = (int)a.size();
            sum.assign(n << 2, 0);
            mx1.assign(n << 2, 0);
            mx2.assign(n << 2, -INF);
            mn1.assign(n << 2, 0);
            mn2.assign(n << 2, INF);
            mxc.assign(n << 2, 0);
            mnc.assign(n << 2, 0);
            lz.assign(n << 2, 0);
            if (n)
                build(1, 0, n, a);
        }
        void pull(int p)
        {
            int lc = p << 1, rc = lc | 1;
            sum[p] = sum[lc] + sum[rc];
            if (mx1[lc] == mx1[rc])
            {
                mx1[p] = mx1[lc];
                mxc[p] = mxc[lc] + mxc[rc];
                mx2[p] = max(mx2[lc], mx2[rc]);
            }
            else if (mx1[lc] > mx1[rc])
            {
                mx1[p] = mx1[lc];
                mxc[p] = mxc[lc];
                mx2[p] = max(mx2[lc], mx1[rc]);
            }
            else
            {
                mx1[p] = mx1[rc];
                mxc[p] = mxc[rc];
                mx2[p] = max(mx1[lc], mx2[rc]);
            }

            if (mn1[lc] == mn1[rc])
            {
                mn1[p] = mn1[lc];
                mnc[p] = mnc[lc] + mnc[rc];
                mn2[p] = min(mn2[lc], mn2[rc]);
            }
            else if (mn1[lc] < mn1[rc])
            {
                mn1[p] = mn1[lc];
                mnc[p] = mnc[lc];
                mn2[p] = min(mn2[lc], mn1[rc]);
            }
            else
            {
                mn1[p] = mn1[rc];
                mnc[p] = mnc[rc];
                mn2[p] = min(mn1[lc], mn2[rc]);
            }
        }
        void apadd(int p, ll x, int len)
        {
            sum[p] += x * len;
            mx1[p] += x;
            if (mx2[p] != -INF)
                mx2[p] += x;
            mn1[p] += x;
            if (mn2[p] != INF)
                mn2[p] += x;
            lz[p] += x;
        }
        void apmin(int p, ll x)
        {
            if (mx1[p] <= x)
                return;
            sum[p] -= (mx1[p] - x) * mxc[p];
            if (mn1[p] == mx1[p])
                mn1[p] = x;
            if (mn2[p] == mx1[p])
                mn2[p] = x;
            mx1[p] = x;
        }
        void apmax(int p, ll x)
        {
            if (mn1[p] >= x)
                return;
            sum[p] += (x - mn1[p]) * mnc[p];
            if (mx1[p] == mn1[p])
                mx1[p] = x;
            if (mx2[p] == mn1[p])
                mx2[p] = x;
            mn1[p] = x;
        }
        void push(int p, int l, int r)
        {
            if (l + 1 == r)
                return;
            int m = (l + r) >> 1;
            int lc = p << 1, rc = lc | 1;
            if (lz[p])
            {
                apadd(lc, lz[p], m - l);
                apadd(rc, lz[p], r - m);
                lz[p] = 0;
            }
            if (mx1[lc] > mx1[p])
                apmin(lc, mx1[p]);
            if (mx1[rc] > mx1[p])
                apmin(rc, mx1[p]);
            if (mn1[lc] < mn1[p])
                apmax(lc, mn1[p]);
            if (mn1[rc] < mn1[p])
                apmax(rc, mn1[p]);
        }
        void build(int p, int l, int r, const vector<ll> &a)
        {
            if (r - l == 1)
            {
                sum[p] = mx1[p] = mn1[p] = a[l];
                mxc[p] = mnc[p] = 1;
                mx2[p] = -INF;
                mn2[p] = INF;
                return;
            }
            int m = (l + r) >> 1;
            build(p << 1, l, m, a);
            build(p << 1 | 1, m, r, a);
            pull(p);
        }
        void radd(int l, int r, ll x)
        {
            if (l < r)
                radd(1, 0, n, l, r, x);
        }
        void radd(int p, int l, int r, int ql, int qr, ll x)
        {
            if (qr <= l || r <= ql)
                return;
            if (ql <= l && r <= qr)
            {
                apadd(p, x, r - l);
                return;
            }
            push(p, l, r);
            int m = (l + r) >> 1;
            radd(p << 1, l, m, ql, qr, x);
            radd(p << 1 | 1, m, r, ql, qr, x);
            pull(p);
        }
        void chmin(int l, int r, ll x)
        {
            if (l < r)
                chmin(1, 0, n, l, r, x);
        }
        void chmin(int p, int l, int r, int ql, int qr, ll x)
        {
            if (qr <= l || r <= ql || mx1[p] <= x)
                return;
            if (ql <= l && r <= qr && mx2[p] < x)
            {
                apmin(p, x);
                return;
            }
            push(p, l, r);
            int m = (l + r) >> 1;
            chmin(p << 1, l, m, ql, qr, x);
            chmin(p << 1 | 1, m, r, ql, qr, x);
            pull(p);
        }
        void chmax(int l, int r, ll x)
        {
            if (l < r)
                chmax(1, 0, n, l, r, x);
        }
        void chmax(int p, int l, int r, int ql, int qr, ll x)
        {
            if (qr <= l || r <= ql || mn1[p] >= x)
                return;
            if (ql <= l && r <= qr && mn2[p] > x)
            {
                apmax(p, x);
                return;
            }
            push(p, l, r);
            int m = (l + r) >> 1;
            chmax(p << 1, l, m, ql, qr, x);
            chmax(p << 1 | 1, m, r, ql, qr, x);
            pull(p);
        }
        ll qsum(int l, int r)
        {
            return l < r ? qsum(1, 0, n, l, r) : 0;
        }
        ll qsum(int p, int l, int r, int ql, int qr)
        {
            if (qr <= l || r <= ql)
                return 0;
            if (ql <= l && r <= qr)
                return sum[p];
            push(p, l, r);
            int m = (l + r) >> 1;
            return qsum(p << 1, l, m, ql, qr) + qsum(p << 1 | 1, m, r, ql, qr);
        }
        ll qmax(int l, int r)
        {
            return l < r ? qmax(1, 0, n, l, r) : -INF;
        }
        ll qmax(int p, int l, int r, int ql, int qr)
        {
            if (qr <= l || r <= ql)
                return -INF;
            if (ql <= l && r <= qr)
                return mx1[p];
            push(p, l, r);
            int m = (l + r) >> 1;
            return max(qmax(p << 1, l, m, ql, qr), qmax(p << 1 | 1, m, r, ql, qr));
        }
        ll qmin(int l, int r)
        {
            return l < r ? qmin(1, 0, n, l, r) : INF;
        }
        ll qmin(int p, int l, int r, int ql, int qr)
        {
            if (qr <= l || r <= ql)
                return INF;
            if (ql <= l && r <= qr)
                return mn1[p];
            push(p, l, r);
            int m = (l + r) >> 1;
            return min(qmin(p << 1, l, m, ql, qr), qmin(p << 1 | 1, m, r, ql, qr));
        }
    };
    struct segtn
    {
        struct Bound
        {
            int x, numerator, invChoices;
        };
        struct Info
        {
            Bound first, last;
            int ways, rise6;
        };
        struct Node
        {
            Info info;
            int setv = -1;
        };
        struct Cover
        {
            Bound value;
            int edge6;
            array<int, 19> ways;
        };
        int n;
        vector<Node> tr;
        vector<Cover> covers;

        static Bound makeBound(int x)
        {
            return {x, int(1LL * x * (x + 2) % mod), int(modpow(x + 1, mod - 2))};
        }
        static int edge6(const Bound &a, const Bound &b)
        {
            if (a.x <= b.x)
                return (3LL * (b.x - a.x) + 1LL * a.numerator * b.invChoices) % mod;
            return 1LL * b.numerator * a.invChoices % mod;
        }
        static Info merge(const Info &a, const Info &b)
        {
            int rise = (0LL + a.rise6 + b.rise6 + edge6(a.last, b.first)) % mod;
            return {a.first, b.last, int(1LL * a.ways * b.ways % mod), rise};
        }
        void init(const vector<int> &a, int q)
        {
            n = 1;
            while (n < (int)a.size())
                n <<= 1;
            tr.resize(n << 1);
            covers.clear();
            covers.reserve(q);
            build(1, 0, n, a);
        }
        void build(int p, int l, int r, const vector<int> &a)
        {
            tr[p].setv = -1;
            if (l + 1 == r)
            {
                int x = l < (int)a.size() ? a[l] : 0;
                Bound b = makeBound(x);
                tr[p].info = {b, b, x + 1, 0};
                return;
            }
            int m = (l + r) >> 1;
            build(p << 1, l, m, a);
            build(p << 1 | 1, m, r, a);
            pull(p);
        }
        void pull(int p)
        {
            tr[p].info = merge(tr[p << 1].info, tr[p << 1 | 1].info);
        }
        void aset(int p, int tag, int len)
        {
            const Cover &c = covers[tag];
            int ways = c.ways[__builtin_ctz(len)];
            int rise = 1LL * (len - 1) * c.edge6 % mod;
            tr[p].info = {c.value, c.value, ways, rise};
            tr[p].setv = tag;
        }
        void push(int p, int l, int r)
        {
            if (l + 1 == r || tr[p].setv < 0)
                return;
            int m = (l + r) >> 1;
            aset(p << 1, tr[p].setv, m - l);
            aset(p << 1 | 1, tr[p].setv, r - m);
            tr[p].setv = -1;
        }
        void rgst(int l, int r, int x)
        {
            covers.emplace_back();
            Cover &c = covers.back();
            c.value = makeBound(x);
            c.edge6 = edge6(c.value, c.value);
            c.ways[0] = x + 1;
            for (int h = 1; (1 << h) <= n; ++h)
                c.ways[h] = 1LL * c.ways[h - 1] * c.ways[h - 1] % mod;
            rgst(1, 0, n, l, r, (int)covers.size() - 1);
        }
        void rgst(int p, int l, int r, int ql, int qr, int tag)
        {
            if (qr <= l || r <= ql)
                return;
            if (ql <= l && r <= qr)
            {
                aset(p, tag, r - l);
                return;
            }
            push(p, l, r);
            int m = (l + r) >> 1;
            rgst(p << 1, l, m, ql, qr, tag);
            rgst(p << 1 | 1, m, r, ql, qr, tag);
            pull(p);
        }
        Info query(int p, int l, int r, int ql, int qr)
        {
            if (ql <= l && r <= qr)
                return tr[p].info;
            push(p, l, r);
            int m = (l + r) >> 1;
            if (qr <= m)
                return query(p << 1, l, m, ql, qr);
            if (m <= ql)
                return query(p << 1 | 1, m, r, ql, qr);
            return merge(query(p << 1, l, m, ql, qr), query(p << 1 | 1, m, r, ql, qr));
        }
        int query(int l, int r)
        {
            Info res = query(1, 0, n, l, r);
            constexpr int inv6 = 166666668;
            ll score6 = (res.rise6 - 3LL * res.last.x) % mod;
            return (score6 + mod) * res.ways % mod * inv6 % mod;
        }
    };
} // namespace seg
template <class T>
inline void addm(T &x, T y)
{
    x = (x + y < mod ? x + y : x + y - mod);
}
template <class T>
inline void subm(T &x, T y)
{
    x = (x - y >= 0 ? x - y : x - y + mod);
}
inline ll mmod(ll x, ll mod)
{
    x %= mod;
    if (x < 0) x += mod;
    return x;
}
struct node
{
    ll x, y;
};
struct node1
{
    pair<int, int> u, v;
};
ll calc(ll ax, ll ay, ll bx, ll by)
{
    return ax * by - ay * bx;
}
int main()
{
    int T;
    io.read(T);
    while (T--)
    {
        node p[3], q[3];
        for (int i = 0; i < 3; ++i)
        {
            io.read(p[i].x, p[i].y);
        }
        for (int i = 0; i < 3; ++i)
        {
            io.read(q[i].x, q[i].y);
        }
        ll ax = p[1].x - p[0].x;
        ll ay = p[1].y - p[0].y;
        ll bx = p[2].x - p[0].x;
        ll by = p[2].y - p[0].y;
        ll dd = calc(ax, ay, bx, by);
        node c[3];
        bool flag = true;
        for (int i = 0; i < 3; ++i)
        {
            ll rx = q[i].x - p[0].x;
            ll ry = q[i].y - p[0].y;
            ll na = calc(rx, ry, bx, by);
            ll nb = calc(ax, ay, rx, ry);
            if (na % dd != 0 || nb % dd !=0)
            {
                flag = false;
                break;
            }
            c[i] = {na / dd, nb / dd};
        }
        // cout << flag << "\n";
        if (flag)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (mmod(c[i].x - c[i].y, 3ll) != i)
                {
                    flag = false;
                    break;
                }
            }
        }
        // cout << flag << "\n";
        if (flag)
        {
            vector<node1> st;
            set<tuple<int, int, int, int>> flag1;
            queue<node1> qu;
            auto adde = [&](node1 s)
            {
                auto k = make_tuple(s.u.first, s.u.second, s.v.first, s.v.second);
                if (flag1.insert(k).second)
                {
                    st.push_back(s);
                    qu.push(s);
                }
            };
            adde({{1, 0}, {0, 1}});
            while (!qu.empty())
            {
                node1 s = qu.front();
                qu.pop();
                pair<int, int> u = s.u, v = s.v;
                adde({{-v.first, -v.second}, {-u.first, -u.second}});
                adde({{v.first - u.first, v.second - u.second}, v});
                adde({u, {u.first - v.first, u.second - v.second}});
            }
            bool ret = false;
            for (node1& s : st)
            {
                if (s.u.first == c[1].x - c[0].x && s.u.second == c[1].y - c[0].y && s.v.first == c[2].x - c[0].x && s.v.second == c[2].y - c[0].y)
                {
                    ret = true;
                    break;
                }
            }
            // cout << << "\n";
            flag = ret;
        }
        // cout << flag << "\n";
        io.writeln((flag ? "yes" : "no"));
    }
}
/*
假设初始向量a=p2-p1 b = p3-p1

操作是等价于把有向边重新排列的

这个东西可以枚举
p1+A B b

给点一个颜色，初始从ci cj ck(0,1,2)
操作i新的颜色是cj+ck-ci
这样子感觉上是很对的
一个是整体平移2b-a 和a+b
*/