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
    const ll mod = 998244353;
    ll ksm(ll p, ll h){ll base = p % mod, res = 1; while(h){if(h & 1ll) res = res * base % mod; base = base * base % mod, h >>= 1ll;} return res;}
    void dec(ll &x, ll y){x = ((x - y) % mod + mod) % mod;}
    void add(ll &x, ll y){x = (x + y) % mod;}
    void add(int &x, int y){x += y; if(x >= mod) x -= mod;}
    void dec(int &x, int y){x -= y; if(x < 0) x += mod;}
    void mul(ll &x, ll y){x = x * y % mod;}
    ll sub(ll x, ll y){return ((x - y) % mod + mod) % mod;}
}
using namespace Calculation;
const int N = 1e2 + 5;
const ll inf = 0x3f3f3f3f3f3f3f3f;
int n, m, s, t, l;
struct edge{
    ll u, v, w, id;
}e[N];
vector<PII> G[N], g[N];
bool vis[N][2], vis2[N];
void dfs(int u){
    vis[u][0] = 1;
    for(auto &[v, i] : G[u]) if(!vis[v][0]) dfs(v);
}
void dfs2(int u){
    vis[u][1] = 1;
    for(auto &[v, i] : g[u]) if(!vis[v][1]) dfs2(v);
}
int d[N];
int main(){
    read(n, m);
    _rep(i, 1, m){
        int u, v, w; read(u, v, w);
        e[i] = {u, v, w, i};
        G[u].pb({v, i}), g[v].pb({u, i});
    }
    read(s, l), t = n + 1;
    _rep(i, 1, l){
        int u; read(u); m++;
        e[m] = {u, t, (int)1e9, m};
        G[u].pb({t, m}), g[t].pb({u, m});
    }
    dfs(s), dfs2(t);
    _rep(i, 1, n + 1) G[i].clear(), g[i].clear();
    sort(e + 1, e + 1 + m, [](edge x, edge y){return x.w < y.w;});
    _rep(i, 1, m){
        ll u = e[i].u, v = e[i].v, w = e[i].w;
        if(vis[u][0] && vis[v][1]) G[u].pb({v, i}), G[v].pb({u, i}), d[u]++, d[v]++;
        else vis2[i] = 1;
    }
    queue<int> q;
    // _rep(i, 1, n + 1) if(vis[i][0] && vis[i][1] && d[i] == 1) q.push(i);
    auto ins = [&](int u, int v, int id){
        // debug("ins (%d,%d,%d)\n", u, v, id);
        vis2[id] = 1;
        if(--d[v] == 1) q.push(v);
        if(--d[u] == 1) q.push(u);
    };
    auto work = [&](){
        while(q.size()){
            int u = q.front(); q.pop();
            // debug("work %d\n", u);
            for(auto &[v, id] : G[u]) if(!vis2[id]) ins(u, v, id);
        }
    };
    // work();
    ll ans = 1e9;
	_rep(s,0,(1<<m)-1){
		ll sumw=0;
		_rep(j,0,m-1)if(s>>j&1)sumw+=e[j+1].w;
		memset(d,0,sizeof(d));
		memset(vis2,0,sizeof(vis2));
		_rep(i, 1, m){
			ll u = e[i].u, v = e[i].v, w = e[i].w;
			if(vis[u][0] && vis[v][1]) d[u]++, d[v]++;
			else vis2[i] = 1;
		}
		queue<int>().swap(q);
		_rep(i, 1, n + 1) if(vis[i][0] && vis[i][1] && d[i] == 1) q.push(i);
		_rep(j,0,m-1)if(s>>j&1)ins(e[j+1].u,e[j+1].v,j+1);
		work();
		bool flg=1;
		_rep(i,1,n+1)if(vis[i][0] && vis[i][1])flg&=d[i]==0;
		if(flg)ans=min(ans,sumw);
	}
	printf("%lld\n",ans);
    // _rep(i, 1, m){
    //     if(vis2[i]) continue;
    //     ll u = e[i].u, v = e[i].v, w = e[i].w;
    //     // debug("solve (%d,%d,%lld)\n", u, v, w);
    //     ins(u, v, i), ans += w;
    //     work();
    //     // debug("--------------\n");
    // }
    // writeln(ans);
    return 0;
}