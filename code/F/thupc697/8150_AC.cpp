
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl "\n"
#define int long long
const int mod = 998244353;
const int maxn = 2e5 + 5;
unordered_map<int, vector<int>> b;
vector<vector<int>> ans;
int get(int w) {
	if (!b[w].empty()) {
		int u = b[w].back();
		b[w].pop_back();
		return u;
	}
	if (w % 3 != 0) return 0;
	vector<int> op;
	op.push_back(3);
	for (int i = 0; i < 3; i++) {
		int u = get(w / 3);
		if (!u) return 0;
		op.push_back(u);
	}
	ans.push_back(op);
	int mino = 0x3f3f3f3f3f3f3f3fll;
	for (int i = 1; i < op.size(); i++) {
		mino = min(mino, op[i]);
	}
	return mino;
}
void Solve() {
	int n, S = 0;
	ans.clear();
	b.clear();
	cin >> n;

	for (int i = 1; i <= n; i++) {
		int tmp; cin >> tmp;
		S += tmp;
		b[tmp].push_back(i);
	}

	int x = S;
	while (x % 2 == 0) x /= 2;
	for (; x < S; x *= 2) {
		for (int w = x; w > 0; w = (w % 3 ? 0 : w / 3)) {
			while (!b[w].empty()) {
				int u = get(w), v = get(w);
				if (!v) {
					cout << "No" << endl;
					return;
				}
				ans.push_back({2, u, v});
				b[w * 2].push_back(min(u, v));
			}
		}
	}
	if (!get(S)) {
		cout << "NO" << endl;
		return;
	}
	cout << "Yes" << endl << ans.size() << endl;
	for (auto &op : ans) {
		for (int u : op) {
			cout << u << " ";
		}
		cout << endl;
	}
}
signed main() {
    // freopen("f.in", "r", stdin);
    // freopen("f.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        Solve();
    }
    return  0;
}
