#include <bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int, int>
#define fi first
#define se second
const int N = 2e5 + 5;
int n, a[N], sm, x, k1, k2, hs[60][60], tmp[60];
vector<pair<PII, PII> > wrk, nw, ans;
set<int> st[60][60];
PII gt(int k) {
	int tot0 = 0, tot1 = 0;
	while(k % 2 == 0) k /= 2, tot0++;
	while(k % 3 == 0) k /= 3, tot1++;
	if(k != 1) return {-1, -1};
	return {tot0, tot1};
}
void solve() {
	cin >> n, sm = x = 0, wrk.clear(), ans.clear();
	for(int i = 1; i <= n; i++) cin >> a[i], x = __gcd(x, a[i]);
	for(int i = 0; i <= 59; i++) {
		for(int j = 0; j <= 59; j++) hs[i][j] = 0, st[i][j].clear();
		tmp[i] = 0;
	}
	for(int i = 1; i <= n; i++) {
		a[i] /= x, sm += a[i];
		PII tp = gt(a[i]);
		if(tp.fi == -1) return cout << "No\n", void();
		hs[tp.fi][tp.se]++, st[tp.fi][tp.se].insert(i);
//		cout << tp.fi << " " << tp.se << "\n";
	}
	PII tp = gt(sm);
	if(tp.fi == -1) return cout << "No\n", void();
	k1 = tp.fi, k2 = tp.se, tmp[k2] = 1;
	for(int i = k1; i >= 0; i--) {
		nw.clear();
		for(int j = 0; j <= k2; j++) tmp[j] -= hs[i][j];
		for(int j = 0; j < k2; j++) {
			int nd = (max(0ll, -tmp[j]) + 2) / 3;
			tmp[j] += nd * 3, tmp[j + 1] -= nd;
			if(nd) nw.push_back({{i, j}, {1, nd}});
		}
		reverse(nw.begin(), nw.end());
		for(auto x : nw) wrk.push_back(x);
//		for(int j = 0; j <= k2; j++) cout << tmp[j] << " ";cout << "\n";
		if(tmp[k2] < 0) return cout << "No\n", void();
		if(i == 0) break;
		for(int j = 0; j <= k2; j++) if(tmp[j]) wrk.push_back({{i - 1, j}, {0, tmp[j]}}), tmp[j] *= 2;
	}
	reverse(wrk.begin(), wrk.end());
	for(auto [x, y] : wrk) {
//		cout << x.fi << " " << x.se << " " << y.fi << " " << y.se << "\n";
		if(y.fi == 1) {
			for(int j = 1; j <= y.se; j++) {
				if(st[x.fi][x.se].size() < 3) return cout << "No\n", void();
				int t1 = *(--st[x.fi][x.se].end());
				st[x.fi][x.se].erase(--st[x.fi][x.se].end());
				int t2 = *(--st[x.fi][x.se].end());
				st[x.fi][x.se].erase(--st[x.fi][x.se].end());
				int t3 = *(--st[x.fi][x.se].end());
				st[x.fi][x.se].erase(--st[x.fi][x.se].end());
				st[x.fi][x.se + 1].insert(t3);
				ans.push_back({{3, t3}, {t2, t1}});
			}
		} else {
			for(int j = 1; j <= y.se; j++) {
				if(st[x.fi][x.se].size() < 2) return cout << "No\n", void();
				int t1 = *(--st[x.fi][x.se].end());
				st[x.fi][x.se].erase(--st[x.fi][x.se].end());
				int t2 = *(--st[x.fi][x.se].end());
				st[x.fi][x.se].erase(--st[x.fi][x.se].end());
				st[x.fi + 1][x.se].insert(t2);
				ans.push_back({{2, t2}, {t1, 0}});
			}
		}
	}
	cout << "Yes\n" << ans.size() << "\n";
	for(auto [x, y] : ans) {
		cout << x.fi << " ";
		if(x.fi == 2) cout << x.se << " " << y.fi << "\n";
		else cout << x.se << " " << y.fi << " " << y.se << "\n";
	}
}


signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}
/*
bc bc
*/