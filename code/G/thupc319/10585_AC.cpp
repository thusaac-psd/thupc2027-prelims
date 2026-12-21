#include <bits/stdc++.h>
using namespace std;
#define int ll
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

int n, m, s, l, fa[maxn], u[maxn], v[maxn], w[maxn], ans = 0;
bool vis[maxn], tag[maxn];
il int find(int x) { while(x != fa[x]) x = fa[x] = fa[fa[x]]; return x; }
void merge(int i, int j) { fa[find(i)] = find(j); }
vector <int> vec[maxn];
queue <int> qu;
struct node { int u, v, w; } ;
vector <node> e;
il bool cmp(node a, node b) { return a.w > b.w; }

void ACehomoxue() {
	n = rd(), m = rd();
    for(int i = 1; i <= n; i++) fa[i] = i;
    for(int i = 1; i <= m; i++) {
        u[i] = rd(), v[i] = rd(), w[i] = rd();
        vec[v[i]].push_back(u[i]);
        e.push_back({u[i], v[i], w[i]});
    }
    sort(e.begin(), e.end(), cmp);
    s = rd(), l = rd();
    for(int b = 0, p, t = l; t--; ) p = rd(), b = !b ? p : b, merge(p, b), vis[p] = true, qu.push(p);
    while(!qu.empty()) {
        int x = qu.front(); qu.pop();
        for(int to : vec[x]) {
            if(!vis[to]) {
                vis[to] = true;
                qu.push(to);
            }
        }
    }
    for(int i = 1; i <= n; i++) vec[i].clear();
    for(int i = 1; i <= m; i++) vec[u[i]].push_back(v[i]);
    qu.push(s), tag[s] = true;
    while(!qu.empty()) {
        int x = qu.front(); qu.pop();
        for(int to : vec[x]) {
            if(!tag[to]) {
                tag[to] = true;
                qu.push(to);
            }
        }
    }
    for(node tmp : e) {
        int u = tmp.u, v = tmp.v, w = tmp.w;
        if(!vis[u] || !vis[v] || !tag[u] || !tag[v]) continue;
        u = find(u), v = find(v);
        if(u == v) ans += w;
        else merge(u, v);
    }
    cout << ans;
    el;
}
