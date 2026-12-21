#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct op { int d, i, j, k; };
void solve() {
	int n; cin >> n;
	vector<ll> a(n + 1);
	map<ll, int> cnt;
	map<ll, queue<int>> pos;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		cnt[a[i]]++, pos[a[i]].push(i);
	}
	vector<op> res;
	while (true) {
		if (cnt.empty()) break;
		auto it = cnt.begin();
		ll v = it->first, c = it->second;
		if (c == 0) { cnt.erase(it); break; }
		if (c == 1) {
			if (cnt.size() == 1) break;
			cout << "No\n"; return;
		}
		if (c % 3 == 0 && c % 2 != 0) {
			while (c >= 3) {
				int i = pos[v].front(); pos[v].pop();
				int j = pos[v].front(); pos[v].pop();
				int k = pos[v].front(); pos[v].pop();
				int mn = min({i, j, k});
				res.push_back({3, i, j, k});
				cnt[3 * v]++, pos[3 * v].push(mn);
				c -= 3;
			}
			cnt[v] = c;
			if (c == 0) cnt.erase(v);
		}
		else if (c % 2 == 0) {
			while (c >= 2) {
				int i = pos[v].front(); pos[v].pop();
				int j = pos[v].front(); pos[v].pop();
				int mn = min({i, j});
				res.push_back({2, i, j, 0});
				cnt[2 * v]++, pos[2 * v].push(mn);
				c -= 2;
			}
			cnt[v] = c;
			if (c == 0) cnt.erase(v);
		}
		else {
			{
				int i = pos[v].front(); pos[v].pop();
				int j = pos[v].front(); pos[v].pop();
				int k = pos[v].front(); pos[v].pop();
				int mn = min({i, j, k});
				res.push_back({3, i, j, k});
				cnt[3 * v]++, pos[3 * v].push(mn);
				c -= 3;
			}
			while (c >= 2) {
				int i = pos[v].front(); pos[v].pop();
				int j = pos[v].front(); pos[v].pop();
				int mn = min({i, j});
				res.push_back({2, i, j, 0});
				cnt[2 * v]++, pos[2 * v].push(mn);
				c -= 2;
			}
			cnt[v] = c;
			if (c == 0) cnt.erase(v);
		}
	}
	cout << "Yes\n" << res.size() << '\n';
	for (auto &[d, i, j, k] : res) {
		if (d == 2) cout << d << ' ' << i << ' ' << j << '\n';
		else cout << d << ' ' << i << ' ' << j << ' ' << k << '\n';
	}
}
int main() {
	srand(time(0));
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int T; cin >> T;
	while (T--) solve();
	return 0;
}