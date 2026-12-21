#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pll;
typedef pair<int, int> pii;
typedef pair<double, double> pdd;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<double> vd;
typedef vector<string> vs;
typedef vector<vi> vvi;
typedef vector<vvi> vvvi;
typedef vector<vvvi> vvvvi;
typedef vector<vll> vvll;
typedef vector<vvll> vvvll;
typedef vector<pii> vpii;
typedef vector<vpii> vvpii;
typedef vector<pll> vpll;
typedef vector<vpll> vvpll;
typedef vector<pdd> vpdd;
typedef vector<vd> vvd;
#define yn(ans) printf("%s\n", (ans)?"Yes":"No")
#define YN(ans) printf("%s\n", (ans)?"YES":"NO")
template<class T> bool chmax(T &a, T b) {
	if (a >= b) return false;
	a = b; return true;
}
template<class T> bool chmin(T &a, T b) {
	if (a <= b) return false;
	a = b; return true;
}
#define FOR(i, s, e, t) for ((i) = (s); (i) < (e); (i) += (t)) 
#define REP(i, e) for (int i = 0; i < (e); ++i) 
#define REP1(i, s, e) for (int i = (s); i < (e); ++i)
#define RREP(i, e) for (int i = (e); i >= 0; --i)
#define RREP1(i, e, s) for (int i = (e); i >= (s); --i)
#define all(v) v.begin(), v.end()
#define pb push_back
#define qb pop_back
#define pf push_front
#define qf pop_front
#define maxe max_element
#define mine min_element
ll inf = 1e18;
#define DEBUG printf("%d\n", __LINE__); fflush(stdout);
template<class T> void print(vector<T> &v, bool withSize = false) {
	if (withSize) cout << v.size() << endl;
	REP(i, v.size()) cout << v[i] << " "; 
	cout << endl;
}
mt19937_64 rng((unsigned int) chrono::steady_clock::now().time_since_epoch().count());

int __FAST_IO__ = []() {
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	return 0;
}();

class Union {
public:
	Union(int _n): n(_n), tot(n), p(n, 0), c(n, 1) {REP(i, n) p[i] = i;}
	int find(int x) {return p[x] == x?x:(p[x] = find(p[x]));}
	bool merge(int x, int y) {
		int a = find(x), b = find(y);
		if (a == b) return false;
		int e = min(a, b), f = max(a, b);
		p[f] = p[e];
		c[e] += c[f];
		c[f] = 0;
		--tot;
		return true;
	}
	int ng() {return tot;}
	int count(int g) {return c[g];}
	
private:
	int n, tot;
	vector<int> p, c;
};

#define TESTS int t; cin >> t; while (t--)
#define TEST 
int main () {  
    int N, M;
    cin >> N >> M;
    vvpii g(N), rg(N);
    ll sum = 0;
    REP(i, M) {
        int u, v, w;
        cin >> u >> v >> w;
        --u, --v;
        g[u].pb({v, w});
        rg[v].pb({u, w});
        sum += w;
    }
    
    int s, Q;
    cin >> s >> Q;
    --s;
    vi r2(N, 0), isQ(N, 0);
    REP(i, Q) {
        int x;
        cin >> x;
        --x;
        isQ[x] = r2[x] = 1;
    }
    
    vi r1(N, 0);
    function<void(int)> dfs = [&](int u) {
        r1[u] = 1;
        for (auto &[v, w]: g[u]) {
            dfs(v);
        }
    };
    dfs(s);
    
    vi vis(N, 0);
    REP(i, N) {
        if (vis[i]) continue;
        
        function<void(int)> dfs2 = [&](int u) {
            if (vis[u]) return;
            r2[u] = 1;
            vis[u] = 1;
            for (auto &[v, w]: rg[u]) dfs2(v);
        };
        if (r2[i]) dfs2(i);
    }
    
    vector<array<int, 3>> edges;
    REP(i, N) {
        for (auto &[j, w]: g[i]) {
            if (r1[i] && r2[j]) edges.pb({w, i, j});
        }
    }
    
    sort(all(edges));
    
    Union U(N + 1);
    for (auto &[w, i, j]: edges) {
        int k = isQ[i] ? N : i;
        int l = isQ[j] ? N : j;
        if (U.merge(k, l)) sum -= w;
    }
    cout << sum;
    
    return 0;
}
