#include<bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
using namespace std;
const int N = 1e6 + 10;
int T, n, a[N], cnt;
vector<int> ans[N];
map<int, vector<int> > mp;
inline void ins(int x, int y) {
	ans[++ cnt] = {x, y};
}
inline void ins(int x, int y, int z) {
	ans[++ cnt] = {x, y, z};
}
inline bool bfs() {
	int x = mp.begin() -> fi;
	vector<int> v = mp.begin() -> se;
	int y = v.size();
	if (y == 1) return mp.size() == 1;
	vector<pii> ch;
	for (int u = 0; u * 2 <= y; u ++)
		if ((y - u * 2) % 3 == 0) {
			ch.emplace_back(u, (y - u * 2) / 3);
			if (ch.size() == 3) break;
		}
	sort (ch.begin(), ch.end(), [&] (pii a, pii b) {
		return min(a.fi, a.se) < min(b.fi, b.se);
	});
	mp.erase(mp.begin());
	for (auto [a, b] : ch) {
		for (int i = 0; i < a; i ++) mp[2 * x].push_back(v[2 * i]);
		for (int i = 0; i < b; i ++) mp[3 * x].push_back(v[2 * a + 3 * i]);
		if (bfs()) {
			for (int i = 0; i < a; i ++) ins(v[2 * i], v[2 * i + 1]);
			for (int i = 0; i < b; i ++) ins(v[2 * a + 3 * i], v[2 * a + 3 * i + 1], v[2 * a + 3 * i + 2]);
			return 1;
		}
		for (int i = 0; i < a; i ++) mp[2 * x].pop_back();
		for (int i = 0; i < b; i ++) mp[3 * x].pop_back();
		if (mp[2 * x].empty()) mp.erase(2 * x);
		if (mp[3 * x].empty()) mp.erase(3 * x);
	}
	mp[x] = v;
	return 0;
}
signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while (T --) {
		cin >> n;
		cnt = 0;
		mp.clear();
		for (int i = 1; i <= n; i ++) cin >> a[i], mp[a[i]].emplace_back(i);
		int base = -1, fl = 1;
		for (int i = 1; i <= n; i ++) {
			int tmp = a[i];
			while (tmp % 2 == 0) tmp /= 2;
			while (tmp % 3 == 0) tmp /= 3;
			if (base == -1) base = tmp;
			else if (base != tmp) fl = 0;
		}
		if (!fl) {
			cout << "NO\n";
			continue;
		}
		bool t = bfs();
		cout << (t ? "YES\n" : "NO\n");
		if (t) {
			cout << cnt << '\n';
			for (int i = cnt; i >= 1; i --) {
				cout << ans[i].size() << ' ';
				for (int x : ans[i]) cout << x << ' ';
				cout << '\n';
			}
		}
	}
	return 0;
}