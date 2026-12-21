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

int n, a[maxn], l[maxn], r[maxn];
vector <int> vec[maxn];

void add(int x, int v) {
	if(v > l[x]) r[x] = l[x], l[x] = v;
	else if(v > r[x]) r[x] = v;
}

void dfs(int x, int fa) {
	l[x] = r[x] = max(0ll, a[x]);
	for(int to : vec[x]) {
		if(to == fa) continue;
		dfs(to, x);
		int d = a[x] - a[to];
		add(x, l[to] + max(0ll, d));
		add(x, r[to] + min(0ll, d));
	}
}

void ACehomoxue() {
	n = rd();
	for(int i = 1; i <= n; i++) a[i] = rd(), vec[i].clear();
	for(int i = 1, u, v; i < n; i++) {
		u = rd(), v = rd();
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	dfs(1, 0);
	cout << l[1] + r[1] - a[1];
	el;
}
