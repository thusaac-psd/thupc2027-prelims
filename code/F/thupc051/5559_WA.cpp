#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fin(x) freopen(#x ".in", "r", stdin);
#define fout(x) freopen(#x ".out", "w", stdout);
#define file(x) fin(x) fout(x)
constexpr int N = 2e5 + 5;
int t, n, p[N], q[N], r[N], sum, maxp, maxq;
vector <int> v[61][39];
vector <tuple <int, int, int, int> > ans;
signed main() {
	cin.tie(0) -> sync_with_stdio(false); 
	cin >> t;
	while(t--) {
		cin >> n, ans.clear(), sum = 0, maxp = 0, maxq = 0;
		for (int i = 1, x; i <= n; ++i) {
			cin >> x, p[i] = q[i] = 0, sum += x;
			while(x % 2 == 0) x /= 2, ++p[i];
			while(x % 3 == 0) x /= 3, ++q[i];
			r[i] = x;
		}
		while(sum % 2 == 0) sum /= 2, ++maxp;
		while(sum % 3 == 0) sum /= 3, ++maxq;
		for (int i = 2; i <= n; ++i) if (r[i] != r[1] || p[i] > maxp || q[i] > maxq) { cout << "No\n"; goto nxt; }
		for (int i = 0; i <= maxp; ++i) for (int j = 0; j <= maxq; ++j) v[i][j].clear();
		for (int i = 1; i <= n; ++i) v[p[i]][q[i]].push_back(i);
		for (int i = 0; i < maxp; ++i) for (int j = maxq; j >= 0; --j) {
			if ((int) v[i][j].size() & 1) {
				int ned = 3;
				for (int k = j - 1; k >= 0; --k) {
					if ((int) v[i][k].size() < ned) { ned = (ned - (int) v[i][k].size()) * 3; continue; }
					while(ned) {
						ned -= 3;
						int x = *v[i][k].rbegin(); v[i][k].pop_back();
						int y = *v[i][k].rbegin(); v[i][k].pop_back();
						int z = *v[i][k].rbegin(); v[i][k].pop_back();
						ans.push_back({3, x, y, z});
						v[i][k + 1].push_back(min({x, y, z}));
					}
					for (int p = k + 1; p < j; ++p) {
						if ((int) v[i][j].size() % 3) { cout << "WTF?!" << endl; return 0; }
						while(v[i][p].size()){
							int x = *v[i][p].rbegin(); v[i][p].pop_back();
							int y = *v[i][p].rbegin(); v[i][p].pop_back();
							int z = *v[i][p].rbegin(); v[i][p].pop_back();
							ans.push_back({3, x, y, z});
							v[i][p + 1].push_back(min({x, y, z}));
						}
 					}
					break;
				}
				if (ned) { cout << "No\n"; goto nxt; }
			}
			if ((int) v[i][j].size() & 1) { cout << "WTF?!!"; return 0; }
			while(v[i][j].size()) {
				int x = *v[i][j].rbegin(); v[i][j].pop_back();
				int y = *v[i][j].rbegin(); v[i][j].pop_back();
				ans.push_back({2, x, y, 0});
				v[i + 1][j].push_back(min(x, y));
			}
		}
		for (int i = 0; i < maxq; ++i) {
			if ((int) v[maxp][i].size() % 3) { cout << "No\n"; goto nxt; }  
			while(v[maxp][i].size()){
				int x = *v[maxp][i].rbegin(); v[maxp][i].pop_back();
				int y = *v[maxp][i].rbegin(); v[maxp][i].pop_back();
				int z = *v[maxp][i].rbegin(); v[maxp][i].pop_back();
				ans.push_back({3, x, y, z});
				v[maxp][i + 1].push_back(min({x, y, z}));
			}
		}
		cout << "Yes\n";
		cout << ans.size() << '\n';
		for (auto i : ans) {
			if (get<0>(i) == 2) cout << 2 << ' ' << get<1>(i) << ' ' << get<2>(i) << '\n';
			if (get<0>(i) == 3) cout << 3 << ' ' << get<1>(i) << ' ' << get<2>(i) << ' ' << get<3>(i) << '\n';	
		}
		nxt:;
	}
}