#include<bits/stdc++.h>

// .const 
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
const db PI = acos(-1);
const db eps = 1e-8;
const int N = 1<<20, mod = 998244353, inv2 = (mod + 1) >> 1;

// .def
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) (0)
#endif
#define mp std::make_pair
#define pb push_back
#define popb pop_back

// .lib 
struct BIT {
    ll _A[1 << 20], _N = (1 << 20) - 1;
    void init(int __N) {
        _N = __N;
        for(int i=1;i<=_N;i++)_A[i] = 0;
    }
    void upd(int x, ll d) {
        for(;x <= _N; x += x & (-x)) _A[x] += d;
    }
    ll qry(int x) {
        ll r = 0;
        for(;x; x -= x & (-x)) r += _A[x];
        return r;
    }
};

namespace LIB {
    // LIB::io 
    ll rd() {
        ll r;
        scanf("%lld", &r);
        return r;
    }
    void wr(int x) {
        printf("%d", x);
    }
    void wrsp(int x) {
        printf("%d ", x);
    }
    void wrln(int x) {
        printf("%d\n", x);
    }
    void wr(ll x) {
        printf("%lld", x);
    }
    void wrsp(ll x) {
        printf("%lld ", x);
    }
    void wrln(ll x) {
        printf("%lld\n", x);
    }
    void wr(db x) {
        printf("%.8f", x);
    }
    void wrsp(db x) {
        printf("%.8f ", x);
    }
    void wrln(db x) {
        printf("%.8f\n", x);
    }
    int rstr(char* _X) {
        scanf("%s", _X + 1);
        return strlen(_X + 1);
    }
    void ri32(int* _X, int _N) {
        for(int i = 1; i <= _N; i++) scanf("%d", _X + i);
    }
    void ri64(ll*  _X, int _N) {
        for(int i = 1; i <= _N; i++) scanf("%lld", _X + i);
    }
    void rf64(db*  _X, int _N) {
        for(int i = 1; i <= _N; i++) scanf("%lf", _X + i);
    }
    void pi32(int* _X, int _N) {
        for(int i = 1; i <= _N; i++) printf("%d%c", _X[i], " \n"[i == _N]);
    }
    void pi64(ll*  _X, int _N) {
        for(int i = 1; i <= _N; i++) printf("%lld%c", _X[i], " \n"[i == _N]);
    }
    // LIB::operation
    std::vector<int> crange(int _L, int _R) {
        std::vector<int> r;
        for(int i = _L; i <= _R; i++) r.push_back(i);
        return r;
    }
    std::vector<int> crangerev(int _L, int _R) {
        std::vector<int> r;
        for(int i = _R; i >= _L; i--) r.push_back(i);
        return r;
    }
    template<typename T>
    T* secmax_element(T *_begin, T *_end) {
        T *fir = nullptr, *sec = nullptr;
        for(T *i = _begin; i != _end; i++) {
            if(fir == nullptr) fir = i;
            else if(*fir <= *i) sec = fir, fir = i;
            else if(sec == nullptr || *sec <= *i) sec = i;
        }
        return sec;
    }
    template<typename T>
    T* secmin_element(T *_begin, T *_end) {
        T *fir = nullptr, *sec = nullptr;
        for(T *i = _begin; i != _end; i++) {
            if(fir == nullptr) fir = i;
            else if(*fir >= *i) sec = fir, fir = i;
            else if(sec == nullptr || *sec >= *i) sec = i;
        }
        return sec;
    }
    ull __rndseed = 3221429014166209760llu, __xorseed = 12349206021129010888llu;
    std::mt19937_64 rng(__rndseed);
    ll randint64(ll l, ll r) {
        std::uniform_int_distribution<> distrib(l, r);
        return distrib(rng);
    }
    ull xorshift(){ 
        __xorseed ^= __xorseed << 13; 
        __xorseed ^= __xorseed >> 7; 
        __xorseed ^= __xorseed << 17; 
        return __xorseed;
    }
    ll randint64fast(ll l, ll r) {
        return xorshift() % (r - l + 1) + l;
    }
    // LIB::math
    template<typename T>
    inline void cmin(T &_x, const T &_y) {
        _x = std::min(_x, _y);
    }
    template<typename T>
    inline void cmax(T &_x, const T &_y) {
        _x = std::max(_x, _y);
    }
    inline int lowbit(int _x) {
        return _x & (-_x);
    }
    inline int qpow(int _x, int _k) {
        int r = 1;
        for(;_k; _k >>= 1, _x = _x * 1ll * _x % mod) if(_k & 1) r = r * 1ll * _x % mod;
        return r;
    }
    inline int modinv(int _x) { 
        return qpow(_x, mod - 2); 
    }
    inline int ilg2(int _x) {
        return 31 - __builtin_clz(_x);
    }
}

using namespace LIB;
using std::vector, std::string, std::queue, std::deque, std::map, std::set;
template<typename T>
using minheap = std::priority_queue<T, std::vector<T>, std::greater<T> >;
template<typename T>
using maxheap = std::priority_queue<T>;
using std::sort, std::min, std::max;

// .intr 
namespace Intr {
    #ifdef OVERRIDE_INTR
    int calc_query(int x) {
        int qans = 0;
        return qans;
    }
    #endif
    int query(int x) {
        printf("? %d\n", x);
        fflush(stdout);
        #ifdef OVERRIDE_INTR
        {
            /*
             * Simulate the interaction. 
             * Only for debug. 
             */
            int r = 0;
            r = calc_query(x);
            debug(": %d\n", r);
            return r;
        }
        #else
        {
            int r = 0;
            scanf("%d", &r);
            return r;
        }
        #endif
    }
    void answer(int x) {
        printf("! %d\n", x);
        fflush(stdout);
    }
}

void init();

// .global 
int n,m,q;
// i32 counter 
int cnt = 0, tot = 0;
// i64 counter 
ll sum = 0;
// global arrays
vector<int> w[N];

// .code
ll a[N];
int A, B, C;
char s[1111][1111];
int b[N], c[N];
vector<int> v[111][111];

bool d23(ll N, int&d2, int&d3) {
    d2 = 0, d3 = 0;
    while(N % 2 == 0) N = N / 2, d2 ++;
    while(N % 3 == 0) N = N / 3, d3 ++;
    return N == 1;
}

int rq[N], sz[N];

int logsz, lo[N], la[N], lb[N], lc[N];

#define assert(x) {if(!x) exit(0);}

void pup3(int i, int j) {
    assert(v[i][j].size() >= 3);
    int a = v[i][j].back(); v[i][j].pop_back();
    int b = v[i][j].back(); v[i][j].pop_back();
    int c = v[i][j].back(); v[i][j].pop_back();
    int t = std::min(std::min(a, b), c);
    v[i][j + 1].pb(t);
    lo[++logsz] = 3; la[logsz] = a, lb[logsz] = b, lc[logsz] = c;
}

void pup2(int i, int j) {
    assert(v[i][j].size() >= 2);
    int a = v[i][j].back(); v[i][j].pop_back();
    int b = v[i][j].back(); v[i][j].pop_back();
    int t = std::min(a, b);
    v[i + 1][j].pb(t);
    lo[++logsz] = 2; la[logsz] = a, lb[logsz] = b;
}

void log() {
    wrln(logsz);
    for(int i:crange(1, logsz)) {
        printf("%d ", lo[i]);
        if(lo[i] == 2) printf("%d %d\n", la[i], lb[i]);
        if(lo[i] == 3) printf("%d %d %d\n", la[i], lb[i], lc[i]);
    }
}

void exec() {
    #define MULTI_TEST (42)
    init();
    n = rd();
    ri64(a, n);
    ll g = a[1];
    for(int i = 1; i <= n; i++) g = std::gcd(g, a[i]);
    for(int i = 1; i <= n; i++) a[i] /= g;
    ll sum = 0;
    for(int i = 1; i <= n; i++) sum += a[i];
    for(int i = 1; i <= n; i++) if(sum % a[i] != 0) {
        puts("No");
        return;
    }
    if(!d23(sum, B, C)) {
        puts("No");
        return;
    }
    for(int i = 0; i <= B; i++) for(int j = 0; j <= C; j++) v[i][j].clear();

    for(int i = 1; i <= n; i++) {
        if(!d23(a[i], b[i], c[i])) {
            puts("No");
            return;
        }
        if(b[i] > B || c[i] > C) {
            puts("No");
            return;
        }
        v[b[i]][c[i]].pb(i);
    }

    // for(int i:crange(0, B)) for(int j:crange(0, C)) debug("%d%c", v[i][j].size(), " \n"[j == C]);

    for(int i = 0; i < B; i++) {
        for(int j = C; j >= 0; j--) 
            rq[j] = 0;
        for(int j = C; j >= 0; j--) {
            sz[j] = v[i][j].size();
            // debug("i%d j%d | rq%d sz%d\n", i, j, rq[j], sz[j]);
            if(rq[j] >= n * 3) {
                puts("No");
                return;
            }
            if(sz[j] < rq[j]) {
                if(j == 0) {
                    puts("No");
                    return;
                }
                rq[j - 1] += 3 * (rq[j] - sz[j]);
                sz[j] = rq[j];
            }
            if((sz[j] - rq[j]) & 1) {
                if(j == 0) {
                    puts("No");
                    return;
                }
                sz[j]++, rq[j - 1] += 3;
            }
        }
        for(int j = 0; j <= C; j++) {
            assert(v[i][j].size() == sz[j]);
            for(int t = 1; t <= rq[j] / 3; t++) pup3(i, j);
            for(int t = 1; t <= (sz[j] - rq[j]) / 2; t++) pup2(i, j);
            assert(v[i][j].size() == 0);
        }
    }

    // debug("test");

    for(int j = 0; j < C; j++) {
        while(v[B][j].size()) {
            // debug("j%d sz%d\n", j, v[B][j].size());
            pup3(B, j);
        }
    }
    puts("Yes");
    log();
    // for(int i:crange(1, n)) ;
    ;
}

void init() {
    logsz = 0;
    return;
}


void global_init() {
    // for(int i=1;i<=N;i++) 
    {
        ;
    }
    return;
}

int main() {
    global_init();
    int t = 1;
    #ifdef LOCAL
        scanf("%d",&t);
    #else
        #ifdef MULTI_TEST
            scanf("%d",&t);
        #endif
    #endif
    while(t--) exec();
}