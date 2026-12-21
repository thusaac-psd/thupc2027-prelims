#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
	int l, r, x, lz;
} c[4 * (int)1e5 + 5];

void pushdown(int x) {
	c[x * 2].lz = c[x].lz;
	c[x * 2 + 1].lz = c[x].lz;
	c[x * 2].x = 0;
	c[x * 2 + 1].x = 0;
	c[x].lz = 0;
}

void build(int x, int l, int r) {
	c[x].l = l;
	c[x].r = r;
	if (l == r) {
		c[x].x = 1;
		c[x].lz = 0;
		return;
	}
	int mid = l + r >> 1;
	build(x * 2, l, mid);
	build(x * 2 + 1, mid + 1, r);
}

void modify(int x, int l, int r) {
	if (l <= c[x].l && c[x].r <= r) {
		c[x].lz = 1;
		c[x].x = 0;
		// cout << c[x].l << ' ' <<c[x].r << '\n';
		return;
	}
	if (c[x].lz)
		pushdown(x);
	int mid = c[x].l + c[x].r >> 1;
	if (l <= mid)
		modify(x * 2, l, r);
	if (r > mid)
		modify(x * 2 + 1, l, r);
}

node query(int x, int p) {
	if (c[x].l == c[x].r) {
		return c[x];
	}
	if (c[x].lz)
		pushdown(x);
	int mid = c[x].l + c[x].r >> 1;
	if (p <= mid)
		return query(x * 2, p);
	else
		return query(x * 2 + 1, p);
}

signed main() {
	int n;
	cin >> n;
	vector<pair<int, int>>ask;
	cout << (n + 1) / 2 << endl;
	for (int i = 1; i + 4 <= n; i += 4) {
		cout << i + 1 << ' ' << i + 2 << endl;
		cout << i + 2 << ' ' << i + 3 << endl;
		ask.push_back({i + 1, i + 2});
		ask.push_back({i + 2, i + 3});
	}
	if (n % 4 == 0) {
		cout << n - 2 << ' ' << n - 1 << endl;
		cout << n - 1 << ' ' << n << endl;
		ask.push_back({n - 2, n - 1});
		ask.push_back({n - 1, n});
	}
	if (n % 4 == 3) {
		cout << n - 1 << ' ' << n - 1 << endl;
		cout << n << ' ' << n << endl;
		ask.push_back({n - 1, n - 1});
		ask.push_back({n, n});
	}
	if (n % 4 == 2) {
		cout << n << ' ' << n << endl;
		ask.push_back({n, n});
	}
	if (n % 4 == 1) {
		cout << n << ' ' << n << endl;
		ask.push_back({n, n});
	}
	string f;
	cin >> f;
	int cnt = 0;
	build(1, 1, n);
	for (auto [a, b] : ask) {
		if (f[cnt] == '0') {
			modify(1, a, b);
		} else {
			modify(1, 1, a - 1);
			modify(1, b + 1, n);
		}
		cnt++;
	}
	// cout << query(1,3).x << '\n';
	for (int i = 1; i <= n; i++) {
		if (query(1, i).x) {
			cout << i;
			return 0;
		}
	}
	// cout << ask.size() << endl;
	return 0;
}