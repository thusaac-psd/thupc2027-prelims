#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair < ll, ll > pii;

struct node {
	pii st1, st2, st3;
	bool operator < (const node & rhs) const {
		if (st1 != rhs.st1) return st1 < rhs.st1;
		if (st2 != rhs.st2) return st2 < rhs.st2;
		return st3 < rhs.st3;
	}
};
pii p[4], q[4];
set < node > st;

void dfs(int step, vector < pii > vec) {
	if (step > 3) {
		node tmp = node{vec[0], vec[1], vec[2]};
		st.insert(tmp);
		return ;
	}
	dfs(step + 1, vec);
	vector < pii > w; w = vec;
	w[0].first = vec[1].first + vec[2].first - vec[0].first;
	w[0].second = vec[1].second + vec[2].second - vec[0].second;
	dfs(step + 1, w);
	w[0] = vec[0];
	w[1].first = vec[0].first + vec[2].first - vec[1].first;
	w[1].second = vec[0].second + vec[2].second - vec[1].second;
	dfs(step + 1, w);
	w[1] = vec[1];
	w[2].first = vec[0].first + vec[1].first - vec[2].first;
	w[2].second = vec[0].second + vec[1].second - vec[2].second;
	dfs(step + 1, w);
}

void solve() {
	st.clear(); vector < pii > f;
	for (int i = 1; i <= 3; i ++) 
		cin >> p[i].first >> p[i].second, f.push_back(p[i]);
	for (int i = 1; i <= 3; i ++) 
		cin >> q[i].first >> q[i].second; 
	dfs(1, f);
//	cout << st.size() << "\n";
	bool ans = 0;
	for (auto x : st) {
		ll x1 = x.st1.first, y1 = x.st1.second;
		ll x2 = x.st2.first, y2 = x.st2.second;
		ll x3 = x.st3.first, y3 = x.st3.second;
		pii d1 = make_pair(q[1].first - x1, q[1].second - y1), d2 = make_pair(q[2].first - x2, q[2].second - y2), d3 = make_pair(q[3].first - x3, q[3].second - y3);
		if (!(d1 == d2 && d2 == d3)) continue ;
		ll k1 = x2 + x3 - 2 * x1, k2 = 2 * x3 - x2 - x1, k3 = q[1].first - x1;
		ll k4 = y2 + y3 - 2 * y1, k5 = 2 * y3 - y2 - y1, k6 = q[1].second - y1;
		if (k1 * k5 == k2 * k4) continue ;
		if ((k3 * k5 - k2 * k6) % (k1 * k5 - k2 * k4) == 0 && (k3 * k4 - k1 * k6) % (k2 * k4 - k1 * k5) == 0) {
			ans = 1;
			break ;
		}
	}
	if (ans) cout << "Yes\n";
	else cout << "No\n";
}

int main() {
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int t; cin >> t;
	while (t --) solve();
	
	return 0;
}
