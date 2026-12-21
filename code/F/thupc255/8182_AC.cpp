#include <bits/stdc++.h>
using namespace std;

int T, n, W, H;
long long a[200010];
long long f[70][70], tar[70][70];
vector<long long> id[70][70];

struct Oper{
	int i, j, k;
};
vector<Oper> ops;

long long gcd(long long a, long long b) {
	if (a < b) swap(a, b);
	if (!b) return a;
	return gcd(b, a % b);
}

void Merge2(int i, int j) {
	int p = id[i][j].back(); id[i][j].pop_back();
	int q = id[i][j].back(); id[i][j].pop_back();
	if (p > q) swap(p, q);
	ops.push_back(Oper{p, q, 0});
	id[i + 1][j].push_back(p);
	f[i][j] -= 2, ++f[i + 1][j];
	return;
}

void Merge3(int i, int j) {
	int p = id[i][j].back(); id[i][j].pop_back();
	int q = id[i][j].back(); id[i][j].pop_back();
	int r = id[i][j].back(); id[i][j].pop_back();
	if (p > q) swap(p, q);
	if (q > r) swap(q, r);
	if (p > q) swap(p, q);
	ops.push_back(Oper{p, q, r});
	id[i][j + 1].push_back(p);
	f[i][j] -= 3, ++f[i][j + 1];
	return;
}

bool Upmerge(int i) {
	for (int j = 0; j < H; ++j) {
		while (f[i][j] >= 3) Merge3(i, j);
		while (f[i][j] >= 2 && i < W) Merge2(i, j);
	}
	while (f[i][H] >= 2 && i < W) Merge2(i, H);
	for (int j = 0; j <= H; ++j) {
		if ((i < W || j < H) && f[i][j]) return 0;
	}
	return 1;
}

int main()
{
	// freopen("f.in", "r", stdin);
	// freopen("f.out", "w", stdout);
	cin >> T;
	while (T--) {
		cin >> n;
		a[0] = 0;
		for (int i = 1; i <= n; ++i) cin >> a[i], a[0] = gcd(a[i], a[0]);
		for (int i = 1; i <= n; ++i) a[i] /= a[0];
		bool flag = 1;
		a[0] = 0;
		for (int i = 1; i <= n; ++i) a[0] += a[i];
		for (int i = 0; i <= n; ++i) {
			int c2 = 0, c3 = 0;
			while (a[i] > 1 && a[i] % 2 == 0) ++c2, a[i] /= 2;
			while (a[i] > 1 && a[i] % 3 == 0) ++c3, a[i] /= 3;
			if (a[i] > 1) {flag = 0; break;}
			if (i) ++f[c2][c3], id[c2][c3].push_back(i);
			else {
				W = c2, H = c3;
				for (int j = 0; j <= W; ++j) for (int k = 0; k <= H; ++k) {
					f[j][k] = 0, id[j][k].clear();
				}
			}
		}
		ops.clear();
		// cout << W << " " << H << "\n";
		// for (int i = 0; i <= W; ++i, cout << "\n") for (int j = 0; j <= H; ++j) cout << f[i][j] << " ";
		if (!flag) {cout << "No\n"; continue;}
		for (int i = 0; i < W; ++i) {
			long long dem = 0;
			for (int j = H; j >= 0; --j) {
				if (f[i][j] <= dem) dem -= f[i][j];
				else {
					long long c = (f[i][j] - dem) / 2;
					while (c) Merge2(i, j), --c;
					if (f[i][j] > dem) dem = 1;
					else dem = 0;
				}
				dem *= 3;
			}
			if (dem) {flag = 0; break;}
			if (!Upmerge(i)) {flag = 0; break;}
		}
		if (!flag) {cout << "No\n"; continue;}
		if (!Upmerge(W)) flag = 0;
		if (!flag) {cout << "No\n"; continue;}
		cout << "Yes\n";
		cout << ops.size() << "\n";
		for (Oper t : ops) {
			int i = t.i, j = t.j, k = t.k;
			if (k) cout << "3 " << i << " " << j << " " << k << "\n";
			else cout << "2 " << i << " " << j << "\n";
		}
	}
	return 0;
}