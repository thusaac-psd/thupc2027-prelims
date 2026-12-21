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
inline void ins(int x, int y) {ans[++ cnt] = {x, y};}
inline void ins(int x, int y, int z) {ans[++ cnt] = {x, y, z};}
inline bool bfs() {
	int x = mp.begin() -> fi; vector<int> v = mp.begin() -> se;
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
		for (int i = 0; i < a; i ++) mp[2 * x].push_back(v[i]);
		for (int i = 0; i < b; i ++) mp[3 * x].push_back(v[i + a * 2]);
		if (bfs()) {
//			cout << x << "   ";
//			for (int x : v) cout << x << ' ';cout << '\n';
			for (int i = 0; i < a; i ++) ins(v[i], v[i + a]);
			for (int i = 0; i < b; i ++) ins(v[i + a * 2], v[i + b + a * 2], v[i + b * 2 + a * 2]);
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
		int sum = 0;
		mp.clear();
		for (int i = 1; i <= n; i ++) cin >> a[i], sum += a[i], mp[a[i]].emplace_back(i);
		int x = 0, y = 0, r = 1;
		while (sum % 2 == 0) sum >>= 1, x ++, r <<= 1;
		while (sum % 3 == 0) sum /= 3, y ++, r *= 3;
		int fl = 1;
		for (int i = 1; i <= n; i ++) {
			if (a[i] % sum) fl = 0;
			else {
				a[i] /= sum;
				if (r % a[i]) fl = 0;
			}
		} 
		if (!fl) {
			cout << "NO\n";
			break;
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