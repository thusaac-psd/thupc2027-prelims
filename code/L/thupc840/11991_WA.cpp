#include <bits/stdc++.h>
#define int long long
const int N = 2000;
const int P = 1e9 + 7;
int inv[N + 10];
int n, k;
int a[N + 10];
std::vector<int> t[N + 10];
int dis[N + 10][N + 10];
int f[N + 10][2][N + 10];
std::vector<int> p[N + 10], h[N + 10];
std::unordered_map<int, int> prd, cnt, cntv;
std::unordered_map<int, bool> vis;
std::unordered_map<int, int> sum;
int quickPow(int x, int k) {
	int ans = 1;
	for (; k; k>>=1, x = 1LL * x * x % P) {
		if (k & 1)
			ans = 1LL * ans * x % P;
	}
	return ans;
}
void getInv() {
	for (int i = 1; i <= N + 5; i++) {
		inv[i] = quickPow(i, P - 2);
	}
}
void clear() {
	for (int i = 0; i <= n + 2; i++) {
		for (int j = 0; j <= n + 2; j++) {
			f[i][0][j] = f[i][1][j] = 0;
			dis[i][j] = 0;
		}
		t[i].clear();
	}
}
void getDistance(int r, int u, int fa) {
	dis[r][u] = (fa == 0 ? 0 : dis[r][fa] + 1);
	for (int v : t[u]) {
		if (v == fa)
			continue;
		getDistance(r, v, u);
	}
}

void getMid(int u, int d, int fa, std::vector<int> &res) {
	if (u == 0)
		return;
	if (d == -k/2) {
		res.push_back(u);
	}
	for (int v : t[u]) {
		if (v == fa)
			continue;
		getMid(v, d + 1, u, res);
	}
}
void getHead(int u, int d, int fa, std::vector<int> &res) {
	if (u == 0)
		return;
	if (d > -k/2) {
		res.push_back(u);
	}
	for (int v : t[u]) {
		if (v == fa)
			continue;
		getHead(v, d + 1, u, res);
	}
}
int doDP(int u, int fa) {
	int ans = 0;
	std::vector<int> nt(0);
	for (int v : t[u]) {
		if (v != fa) {
			nt.push_back(v);
			ans += doDP(v, u);
		}
	}

	// std::cout << "Calc at u=" << u << std::endl;

	auto loadP = [&](int v, int typ) {
		for (int i = 0, j = -1; i < p[v].size(); i = j + 1) {
			while (j + 1 < p[v].size() && a[p[v][j + 1]] == a[p[v][i]])
				j++;
			if (!prd.count(a[p[v][i]])) prd[a[p[v][i]]] = 1;
			prd[a[p[v][i]]] = 1LL * prd[a[p[v][i]]] * (typ == 1 ? j - i + 2 : inv[j - i + 2]) % P;
			cnt[a[p[v][i]]] += typ * (j - i + 1);
		}
	};

	for (int v : t[u]) {
		p[v].clear();
		getMid(v, 1, u, p[v]);
		std::sort(p[v].begin(), p[v].end(), [&](int x, int y){return a[x] < a[y];});
	}
	t[u] = nt;
	if (k == 0) {
		p[u] = std::vector<int>(1, u);
		loadP(u, 1);
	}
	for (int v : t[u])
		loadP(v, 1);
	for (int v : t[u]) {
		h[v].clear();
		getHead(v, 1, u, h[v]);
	}

	// append
	for (int x = 0; x <= 1; x++) {
		for (int v : t[u]) {
			loadP(v, -1);
			for (int r : h[v]) {
				int ta = (x == 0 ? a[r] + dis[r][u] + k/2 : a[r] - dis[r][u] - k/2);
				if (!prd.count(ta)) prd[ta] = 1;
				// std::cout << "Append x=" << x << " v=" << v << " r=" << r << " : ta=" << ta << " prd=" << prd[ta] << std::endl;
				f[u][x][r] = 1LL * f[v][x][r] * prd[ta] % P;
			}
			loadP(v, 1);
		}
	}
	
	// start
	for (int x = 0; x <= 1; x++) {
		for (int v : t[u]) {
			for (int r : p[v]) {
				if (!vis[a[r]]) {
					f[u][x][r] = (f[u][x][r] + prd[a[r]] - 1) % P;
					vis[a[r]] = 1;
				}
			}
		}
		if (k == 0)
			f[u][x][u] = 1;
		for (int v : t[u]) {
			for (int r : p[v])
				vis[a[r]] = 0;
		}
	}

	// star
	loadP(fa, 1);
	for (int v : t[u]) {
		for (int r : p[v]) {
			if (!vis[a[r]]) {
				ans = (1LL * ans + prd[a[r]] - 1 - cnt[a[r]]) % P;
				// std::cout << "Star a=" << a[r] << " : prd=" << prd[a[r]] << " res=" << prd[a[r]] - 1 - cnt[a[r]] << std::endl;
				vis[a[r]] = 1;
			}
		}
	}
	for (int v : t[u]) {
		for (int r : p[v])
			vis[a[r]] = 0;
	}

	// merge
	for (int v : t[u]) {
		for (int m : p[v])
			cntv[a[m]] += 1;
		
		// chain max
		for (int r : h[v]) {
			int ta = a[r] - dis[r][u] - k/2;
			ans = (ans + (1LL * sum[ta] * inv[cntv[ta] + 1] % P) * f[v][1][r] % P) % P;
			// std::cout << "Chain v=" << v << " r=" << r << " : " << (1LL * sum[ta] * inv[cntv[ta] + 1] % P) * f[v][1][r] % P << std::endl;
		}
		// chain min
		for (int r : h[v]) {
			int ta = a[r] + dis[r][u] + k/2;
			if (!prd.count(ta)) prd[ta] = 1;
			sum[ta] = (sum[ta] + (1LL * prd[ta] * inv[cntv[ta] + 1] % P) * f[v][0][r] % P) % P;
		}

		// start max
		for (int r : h[v]) {
			int ta = a[r] + dis[r][u] + k + k/2;
			if (!prd.count(ta)) prd[ta] = 1;
			ans = (ans + f[v][0][r] * (1LL * prd[ta] * inv[cntv[ta] + 1] - 1) % P) % P;
			// std::cout << "Smax v=" << v << " r=" << r << " : ta=" << ta << " res=" << 1LL * f[v][0][r] * (prd[ta] * inv[cntv[ta] + 1] - 1) % P << std::endl;
		}
		// start min
		for (int r : h[v]) {
			int ta = a[r] - dis[r][u] - k - k/2;
			if (!prd.count(ta)) prd[ta] = 1;
			ans = (ans + f[v][1][r] * (1LL * prd[ta] * inv[cntv[ta] + 1] - 1) % P) % P;
			// std::cout << "Smin v=" << v << " r=" << r << " : ta=" << ta << " res=" << 1LL * f[v][1][r] * (prd[ta] * inv[cntv[ta] + 1] - 1) % P << std::endl;
		}

		for (int m : p[v])
			cntv[a[m]] = 0;
	}
	for (int v : t[u]) {
		for (int r : h[v]) {
			int ta = a[r] + dis[r][u] + k/2;
			sum[ta] = 0;
		}
	}

	if (k == 0)
		loadP(u, -1);
	for (int v : t[u])
		loadP(v, -1);
	loadP(fa, -1);

	// for (int r = 1; r <= n; r++) {
	// 	if (f[u][0][r]) std::cout << "f min u=" << u << " r=" << r << " = " << f[u][0][r] << std::endl;
	// 	if (f[u][1][r]) std::cout << "f max u=" << u << " r=" << r << " = " << f[u][1][r] << std::endl;
	// }

	// std::cout << "Answer subtree u=" << u << " = " << ans << std::endl;
	return ans;
}

signed main() {
	getInv();

	int T;
	std::cin >> T;
	for (int _ = 1; _ <= T; _++) {
		std::cin >> n >> k;
		for (int i = 1; i < n; i++) {
			int a, b;
			std::cin >> a >> b;
			t[a].push_back(b);
			t[b].push_back(a);
		}
		for (int i = 1; i <= n; i++)
			std::cin >> a[i];
		int ans = 0;
		for (int i = 1; i <= n; i++) {
			ans += 1;
			getDistance(i, i, 0);
		}

		if (std::abs(k) % 2 == 1 || k > 0) {
			for (int i = 1; i <= n; i++) {
				for (int j = i + 1; j <= n; j++) {
					ans += (std::abs(a[i] - a[j]) == dis[i][j] + k);
				}
			}
			std::cout << ans << '\n';
			clear();
			continue;
		}
		// k % 2 == 0 && k <= 0
		ans += doDP(1, 0);
		std::cout << ans << '\n';
		clear();
	}
}

/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0

7
5
8

*/