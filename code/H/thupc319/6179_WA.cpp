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
	t = rd();
	while(t--) ACehomoxue();
	AK;
}
const int mod = 998244353, maxn = 2 * 1e6 + 18;

int n, r, a[maxn], ans = 0, sum, v[maxn], fa[maxn];
vector <int> vec[maxn], pos;
bool vis[maxn];
il bool cmp(int i, int j) { return a[i] < a[j]; }
void init() { sum = 1; for(int i = 1; i <= n; i++) vis[i] = false, v[i] = vec[i].size(), fa[i] = i; }
il int find(int x) { while(x != fa[x]) x = fa[x] = fa[fa[x]]; return x; }
void merge(int x, int y) {
    x = find(x), y = find(y);
    if(x != y) sum -= ((v[x] > 1) + (v[y] > 1)), fa[y] = x, v[x] = v[x] + v[y] - 2, sum += (v[x] > 1);
}

void ACehomoxue() {
	n = rd(), ans = 0, pos.clear();
    for(int i = 1; i <= n; i++) a[i] = rd(), pos.push_back(i), vec[i].clear();
    for(int i = 1, u, v; i < n; i++) {
        u = rd(), v = rd();
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    if(n == 1) { cout << abs(a[1]); el; AC; }
    if(n == 2) {
        if(a[1] * a[2] > 0) cout << max(abs(a[1]), abs(a[2]));
        else cout << abs(a[1]) + abs(a[2]);
        el;
        AC;
    }
    sort(pos.begin(), pos.end(), cmp);
    init();
    int lst = -1e9;
    for(int i : pos) {
        if(a[i] > 0) ans += sum * (a[i] - max(lst, 0ll));
        lst = a[i], vis[i] = true, sum += (v[i] > 1);
        for(int to : vec[i]) {
            if(vis[to]) merge(to, i);
        }
    }
    reverse(pos.begin(), pos.end());
    init(), lst = 1e9;
    for(int i : pos) {
        if(a[i] < 0) ans += sum * (min(0ll, lst) - a[i]);
        lst = a[i], vis[i] = true, sum += (v[i] > 1);
        for(int to : vec[i]) {
            if(vis[to]) merge(to, i);
        }
    }
    cout << ans;
    el;
}
