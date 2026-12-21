#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
	int n; cin >> n;
	vector<int> a(n + 1);
	for(int i = 1; i <= n; i++) cin >> a[i];
	int S = accumulate(a.begin(), a.end(), 0ll);
	vector<int> p(n + 1), q(n + 1);
	bool flag = 1;
	int P = 0, Q = 0;
	int temp = S;
	while(temp % 2 == 0) P++, temp /= 2;
	while(temp % 3 == 0) Q++, temp /= 3;
	vector<vector<vector<int> > > buc(Q + 1, vector<vector<int> > (P + 1));
	for(int i = 1; i <= n; i++) {
		if(a[i] % temp) { flag = 0; break; }
		int x = a[i] / temp;
		while(x % 2 == 0) x /= 2, p[i]++;
		while(x % 3 == 0) x /= 3, q[i]++;
		if(x != 1) { flag = 0; break; }
		buc[q[i]][p[i]].push_back(i);
	}
	vector<array<int, 4> > ans;
	if(!flag) { cout << "No\n"; return; }
	for(int i = 0; i < Q; i++) {
		vector<int> c(P + 1), right(P + 1), r(P + 1), up(P + 1);
		for(int j = 0; j <= P; j++) c[j] = buc[i][j].size();
		int pre = 0;
		for(int j = 0; j <= P; j++) {
			r[j] = 2 * (c[j] + pre) % 3;
			pre = r[j];
		}
		if(r[P] != 0) { flag = 0; break; }
		right[P] = 0;
		for(int j = P; j >= 1; j--) {
			int need = max(0ll, 2 * right[j] - c[j]);
			right[j - 1] = need + (r[j - 1] - need % 3 + 3) % 3;
		}
		if(2 * right[0] > c[0]) { flag = 0; break; }
		for(int j = 0; j <= P; j++) {
			int temp = c[j] + (j ? right[j - 1] : 0);
			up[j] = (temp - 2 * right[j]) / 3;
		}
		for(int j = 0; j <= P; j++) {
			sort(buc[i][j].begin(), buc[i][j].end(), less<int>());
			int pos = 0;
			for(int k = 1; k <= right[j]; k++) {
				int x = buc[i][j][pos++], y = buc[i][j][pos++];
				ans.push_back({2, x, y, 0});
				if(j < P) buc[i][j + 1].push_back(x);
			}
			for(int k = 1; k <= up[j]; k++) {
				int x = buc[i][j][pos++], y = buc[i][j][pos++], z = buc[i][j][pos++];
				ans.push_back({3, x, y, z}); buc[i + 1][j].push_back(x);
			}
		}
	}
	if(!flag) { cout << "No\n"; return; }
	for(int i = 0; i < P; i++) {
		sort(buc[Q][i].begin(), buc[Q][i].end(), less<int>());
		if(buc[Q][i].size() % 2 != 0) { flag = 0; break; }
		for(int j = 0; j < buc[Q][i].size(); j += 2) {
			int x = buc[Q][i][j], y = buc[Q][i][j + 1];
			ans.push_back({2, x, y, 0}); buc[Q][i + 1].push_back(x);
		}
	}
	if(!flag || buc[Q][P].size() != 1) { cout << "No\n"; return; }
	cout << "Yes\n";
	cout << ans.size() << '\n';
	for(auto [op, x, y, z] : ans)
		if(op == 2) cout << op << ' ' << x << ' ' << y << '\n';
		else cout << op << ' ' << x << ' ' << y << ' ' << z << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	// For Problem with file IO
	// #ifndef CPH
	//   freopen(".in", "r", stdin);
	//   freopen(".out", "w", stdout);
	// #endif
	int t = 1;
	cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}