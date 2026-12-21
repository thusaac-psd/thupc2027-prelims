#include <bits/stdc++.h>
#define _rep(i, x, y) for(int i = x; i <= y; ++i)
#define _req(i, x, y) for(int i = x; i >= y; --i)
#define _rev(i, u) for(int i = head[u]; i; i = e[i].nxt)
#define pb push_back
#define fi first
#define se second
#define mst(f, i) memset(f, i, sizeof f)
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> PII;
namespace fastio{
    #ifdef ONLINE_JUDGE
    char ibuf[1 << 20],*p1 = ibuf, *p2 = ibuf;
    #define get() p1 == p2 && (p2 = (p1 = ibuf) + fread(ibuf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1++
    #else
    #define get() getchar()
    #endif
    template<typename T> inline void read(T &t){
        T x = 0, f = 1;
        char c = getchar();
        while(!isdigit(c)){
            if(c == '-') f = -f;
            c = getchar();
        }
        while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
        t = x * f;
    }
    template<typename T, typename ... Args> inline void read(T &t, Args&... args){
        read(t);
        read(args...);
    }
    template<typename T> void write(T t){
        if(t < 0) putchar('-'), t = -t;
        if(t >= 10) write(t / 10);
        putchar(t % 10 + '0');
    }
    template<typename T, typename ... Args> void write(T t, Args... args){
        write(t), putchar(' '), write(args...);
    }
    template<typename T> void writeln(T t){
        write(t);
        puts("");
    }
    template<typename T> void writes(T t){
        write(t), putchar(' ');
    }
    #undef get
};
using namespace fastio;
#define multitest() int T; read(T); _rep(tCase, 1, T)
namespace Calculation{
    const ll mod = 1e9 + 7;
    ll ksm(ll p, ll h){ll base = p % mod, res = 1; while(h){if(h & 1ll) res = res * base % mod; base = base * base % mod, h >>= 1ll;} return res;}
    void dec(ll &x, ll y){x = ((x - y) % mod + mod) % mod;}
    void add(ll &x, ll y){x = (x + y) % mod;}
    void add(int &x, int y){x += y; if(x >= mod) x -= mod;}
    void dec(int &x, int y){x -= y; if(x < 0) x += mod;}
    void mul(ll &x, ll y){x = x * y % mod;}
    ll sub(ll x, ll y){return ((x - y) % mod + mod) % mod;}
}
using namespace Calculation;
const int N = 2005, _ = 2000;
int n, p[N], rk[N];
ll k, a[N], pw[N];
vector<int> G[N];
bool vis[N];
namespace sol0{
    ll dfs(int u, int fa, ll t, ll cnt){
        ll res = 0;
        if(!vis[u] && a[u] == t) add(res, pw[cnt]), cnt++;
        for(auto &v : G[u]) if(v != fa) add(res, dfs(v, u, t + 1, cnt));
        return res;
    }
}
namespace sol2{
    int dfs(int u, int fa, ll t){
        int res = !vis[u] && a[u] == t;
        for(auto &v : G[u]) if(v != fa) res += dfs(v, u, t + 1);
        return res;
    }
}
ll ans, len, rt;
int dep[N], maxd[N], son[N];
void dfs0(int u, int fa){
    dep[u] = dep[fa] + 1, maxd[u] = 0, son[u] = 0;
    for(auto &v : G[u]) if(v != fa){
        dfs0(v, u);
        maxd[u] = max(maxd[u], maxd[v] + 1), son[u] = (!son[u] || maxd[v] > maxd[son[u]]) ? v : son[u];
    }
}
ll calc(int u, int fa, ll t){
    if(!t) return !vis[u] && a[u] - a[rt] == dep[u] - dep[rt] + k;
    ll res = 0;
    for(auto &v : G[u]) if(v != fa) res += calc(v, u, t - 1);
    return res;
}
ll w[N];
int buf[N << 1], *obuf = buf, *f[N];
void dfs2(int u, int fa, int t){
    if(u == t) f[u] = obuf, obuf += maxd[u] + 1;
    if(son[u]) f[son[u]] = f[u] + 1, dfs2(son[u], u, t);
    f[u][0] = !vis[u] && a[u] - a[rt] == dep[u] - dep[rt] + k;
    for(auto &v : G[u]) if(v != fa && v != son[u]){
        dfs2(v, u, v);
        _rep(i, 0, maxd[v]) f[u][i + 1] += f[v][i];
    }
    if(len - 1 <= maxd[u]) w[u] = f[u][len - 1];
    else w[u] = 0;
}
void dfs(int u, int fa, ll cur){
    ll tot = 1;
    for(auto &v : G[u]) if(v != fa){
        // w[v] = calc(v, u, len - 1);
        if(w[v]) tot = tot * (w[v] + 1) % mod;
    }
    add(ans, sub(tot, 1) * cur % mod);
    for(auto &v : G[u]) if(v != fa){
        ll ncur = cur * tot % mod * ksm(w[v] + 1, mod - 2) % mod;
        dfs(v, u, ncur);
    }
}
void work(int u){
    vis[u] = 1, rt = u;
    if(k > 0 || (k < 0 && (k & 1))){
        add(ans, sol2::dfs(u, 0, a[u] + k) + 1);
        return;
    }
    if(!k){
        add(ans, sol0::dfs(u, 0, a[u], 0) + 1);
        return;
    }
    dfs0(u, 0);
    // debug("work %d\n", u);
    len = (-k) / 2;
    dfs2(u, 0, u);
    // debug("finish\n");
    dfs(u, 0, 1);
    add(ans, 1);
    _rep(i, 0, 2 * n) buf[i] = 0; obuf = buf;
    _rep(i, 1, n) dep[i] = maxd[i] = son[i] = w[i] = 0;
    // debug("u:%d %d\n", u, ans);
}
void clr(){
    _rep(i, 1, n) G[i].clear(), w[i] = dep[i] = vis[i] = son[i] = p[i] = rk[i] = 0;
    ans = len = rt = 0;
}
int main(){
    pw[0] = 1; _rep(i, 1, _) pw[i] = pw[i - 1] * 2 % mod;
    multitest(){
        read(n, k);
        _rep(i, 2, n){
            int u, v; read(u, v);
            G[u].pb(v), G[v].pb(u);
        }
        _rep(i, 1, n) read(a[i]);
        _rep(i, 1, n) p[i] = i;
        sort(p + 1, p + 1 + n, [](int x, int y){return a[x] < a[y];});
        _rep(i, 1, n) rk[p[i]] = i;
        _rep(i, 1, n) work(p[i]);
        writeln(ans);
        clr();
    }
    return 0;
}