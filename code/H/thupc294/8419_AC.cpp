#include <bits/stdc++.h>
using namespace std;

namespace SOL {

using i64 = long long;
void debug(const char *msg, ...) {
#ifdef CLESIP
    va_list arg;
    static char pbString[512];
    va_start(arg,msg);
    vsprintf(pbString,msg,arg);
    cerr << "[DEBUG] " << pbString << "\n";
    va_end(arg);
#endif    
}
template<typename T, typename L>
bool chkmax(T &x, L y) { if (x < y) return x = y, true; return false; }
template<typename T, typename L>
bool chkmin(T &x, L y) { if (y < x) return x = y, true; return false; }

const int N = 2e6 + 10;
int n, a[N];
i64 f[N], ans;
vector<int> adj[N];

void dfs(int x, int fa) {
	f[x] = abs(a[x]);
	i64 mx = 0, semx = 0;
	for (int y : adj[x]) if (y != fa) {
		dfs(y, x);
		i64 val = f[y] + abs(a[y] - a[x]);
		f[x] = max(f[x], val);
		if (mx < val) {
			semx = mx;
			mx = val;
		} else if (semx < val) {
			semx = val;
		}
	}

	ans = max(ans, semx + mx);
	ans = max(ans, f[x] + abs(a[x]));
}

void solve() {
	cin >> n;

	ans = 0;

	for (int i = 1; i <= n; i ++)
		adj[i].clear();

	for (int i = 1; i <= n; i ++)
		cin >> a[i];

	for (int i = 1, x, y; i < n; i ++) {
		cin >> x >> y;

		adj[x].push_back(y), adj[y].push_back(x);
	}

	dfs(1, 0);

	cout << ans / 2 << "\n";
}

}
int main() {
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int tt; cin >> tt;
	while (tt --)
		SOL::solve();
	return 0;
}