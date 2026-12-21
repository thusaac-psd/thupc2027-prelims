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
int n, arr[N], a[N], b[N];
array<int, 2> edge[N];
vector<int> adj[N];

void solve() {
	cin >> n;

	for (int i = 1; i <= n; i ++)
		adj[i].clear();

	for (int i = 1; i <= n; i ++)
		cin >> arr[i];

	for (int i = 1, x, y; i < n; i ++) {
		cin >> x >> y;
		edge[i] = { x, y };
		adj[x].push_back(y), adj[y].push_back(x);
	}

	for (int i = 1; i <= n; i ++) {
		a[i] = b[i] = 0;
		if (arr[i] > 0) {
			a[i] = arr[i];
		} else {
			b[i] = -arr[i];
		}
	}

	i64 ans = 0;
	for (int i = 1; i <= n; i ++)
		ans += a[i] + b[i];

	for (int i = 1; i < n; i ++) {
		auto [x, y] = edge[i];
		ans -= min(a[x], a[y]);
		ans -= min(b[x], b[y]);
	}

	vector<pair<int, int>> vec;
	for (int i = 1; i <= n; i ++) {
		vec.push_back(make_pair(a[i], i));
		vec.push_back(make_pair(b[i], i));
	}

	sort(vec.begin(), vec.end());
	reverse(vec.begin(), vec.end());

	for (auto [_, u] : vec) {
		int cnt = 0;
		int mx = 0, semx = 0;

		auto add = [&](int v) {
			cnt += 1;
			if (v > mx) {
				semx = mx;
				mx = v;
			} else if (v > semx) {
				semx = v;
			}
		};

		for (int v : adj[u]) {
			if (a[v] > a[u]) {
				add(a[v] - a[u]);
			}
			if (b[v] > b[u]) {
				add(b[v] - b[u]);
			}
		}

		if (cnt > 1) {
			ans -= a[u];
			ans -= b[u];

			for (int v : adj[u]) {
				ans += min(a[u], a[v]);
				ans += min(b[u], b[v]);
			}

			a[u] += semx, b[u] += semx;

			ans += a[u];
			ans += b[u];

			for (int v : adj[u]) {
				ans -= min(a[u], a[v]);
				ans -= min(b[u], b[v]);
			}
		}
	}

	cout << ans << "\n";
}

}
int main() {
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int tt; cin >> tt;
	while (tt --)
		SOL::solve();
	return 0;
}