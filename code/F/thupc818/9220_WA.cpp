#include <bits/stdc++.h>
#define int long long
using namespace std;

int T;
int n, cnt;
struct node {
	int a, id;
	bool operator < (const node b) const {
		return a > b.a;
	}
};

node x[200005];
vector <int> ans[200005];

void solve () {
	cin >> n;
	cnt = 0;
	priority_queue <node> pq;
	for (int i = 1; i <= n; ++i) {
		cin >> x[i].a;
		x[i].id = i;
		ans[i].clear();
		pq.push(x[i]);
	}
	while (pq.size() > 1) {
		int num = 0;
		vector <node> v;
		v.push_back(pq.top());
		pq.pop();
		while (!pq.empty() && pq.top().a == v[0].a) {
			v.push_back(pq.top());
			pq.pop();
		}
		if (v.size() == 1) {
			cout << "No\n";
			return;
		}
		if (v.size() % 2 == 1) {
			for (int i = 0; i + 3 < v.size(); i += 2) {
				pq.push({2 * v[i].a, min(v[i].id, v[i + 1].id)});
				ans[++cnt].push_back(2);
				ans[cnt].push_back(v[i].id);
				ans[cnt].push_back(v[i + 1].id);
			}
			pq.push({3 * v[0].a, min(v[v.size() - 1].id, min(v[v.size() - 2].id, v[v.size() - 3].id))});
			ans[++cnt].push_back(3);
			ans[cnt].push_back(v[v.size() - 1].id);
			ans[cnt].push_back(v[v.size() - 2].id);
			ans[cnt].push_back(v[v.size() - 3].id);
		} else {
			for (int i = 0; i + 1 < v.size(); i += 2) {
				pq.push({2 * v[i].a, min(v[i].id, v[i + 1].id)});
				ans[++cnt].push_back(2);
				ans[cnt].push_back(v[i].id);
				ans[cnt].push_back(v[i + 1].id);
			}
		}
	}
	cout << "Yes\n";
	cout << cnt << "\n";
	for (int i = 1; i <= cnt; ++i) {
		for (int j = 0; j < ans[i].size(); ++j) {
			cout << ans[i][j] << " ";
		}
		cout << "\n";
	}
}

signed main () {
	cin >> T;
	while (T--) {
		solve();
	}
	return 0;
}