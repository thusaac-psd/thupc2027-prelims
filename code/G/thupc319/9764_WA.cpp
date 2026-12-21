#include <bits/stdc++.h>
using namespace std;
#define int int
#define ll long long
#define usd unsigned
#define el putchar('\n')
#define lowbit(x) (x & (-x))
#define AC return 
#define AK return 0
#define YS cout << "YES"
#define NO cout << "NO"
#define Ys cout << "Yes"
#define No cout << "No"
#define ys cout << "yes"
#define no cout << "no"
#define ls(i) ch[i][0]
#define rs(i) ch[i][1]
#define debug(num) cerr << #num << ' ' << num << '\n'
#define void inline void
#define il inline
#define Mod(x) (((x) % mod + mod) % mod)
#define pii pair <int, int>
#define pll pair <ll, ll>
il char gc() { char c; while((c = getchar()) <= ' ') ; return c; }
il int rd() {
	char c; int x, f = 1;
	while(!isdigit(c = getchar())) if(c == '-') f *= -1;
	x = c ^ 48;
	while(isdigit(c = getchar())) x = (x << 3) + (x << 1) + (c ^ 48);
	return x * f;
}
void ACehomoxue();
signed main() {
	srand(time(0));
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	int t = 1;
	// t = rd();
	while(t--) ACehomoxue();
	AK;
}
const int mod = 998244353, maxn = 3 * 1e5 + 18;

int n, m, s, l, in[maxn], out[maxn], fa[maxn], u[maxn], v[maxn], w[maxn], ans = 0;
il int find(int x) { while(x != fa[x]) x = fa[x] = fa[fa[x]]; return x; }
void merge(int i, int j) {
    i = find(i), j = find(j);
    if(i == j) AC;
    u[j] = u[i], w[j] = min(w[j], w[i]), fa[i] = j;
}
bool tag[maxn], vis[maxn];
queue <int> qu;
vector <pii> vec[maxn];

int be[maxn], dfn[maxn], low[maxn], tot = 0;
vector <int> stk;
bool is[maxn];
void tarjan(int x) {
    dfn[x] = low[x] = ++tot;
    is[x] = true;
    stk.push_back(x);
    for(pii tmp : vec[x]) {
        int to = tmp.first;
        if(!dfn[to]) tarjan(to), low[x] = min(low[x], low[to]);
        if(is[to]) low[x] = min(low[x], dfn[to]);
    }
    if(dfn[x] == low[x]) {
        be[x] = x;
        is[x] = false;
        while(stk.back() != x) {
            be[stk.back()] = x;
            is[stk.back()] = false;
            stk.pop_back();
        }
        stk.pop_back();
    }
}

void ACehomoxue() {
	n = rd(), m = rd();
    for(int i = 1; i <= m; i++) {
        u[i] = rd(), v[i] = rd(), w[i] = rd(), fa[i] = i;
        in[v[i]] = in[v[i]] ? -1 : i, out[u[i]] = out[u[i]] ? -1 : i;
        vec[v[i]].push_back({u[i], 0});
    }
    s = rd(), l = rd();
    for(int p, t = l; t--; ) p = rd(), tag[p] = vis[p] = true, qu.push(p);
    for(int i = 1; i <= n; i++) {
        if(i != s && in[i] > 0 && out[i] > 0) {
            merge(in[i], out[i]);
        }
    }
    while(!qu.empty()) {
        int x = qu.front(); qu.pop();
        for(auto tmp : vec[x]) {
            int to = tmp.first;
            if(!vis[to]) {
                vis[to] = true;
                qu.push(to);
            }
        }
    }
    for(int i = 1; i <= n; i++) vec[i].clear();
    for(int i = 1; i <= m; i++) {
        if(find(i) == i && vis[u[i]] && vis[v[i]]) {
            vec[u[i]].push_back({v[i], w[i]});
        }
    }
    tarjan(s);
    for(int i = 1; i <= n; i++) {
        if(!vis[i]) continue;
        int s = 0, mx = 0;
        for(pii tmp : vec[i]) {
            int to = tmp.first, w = tmp.second;
            if(be[to] != be[i]) mx = max(mx, w);
            s += w;
        }
        ans += s - mx;
    }
    cout << ans;
    el;
}
