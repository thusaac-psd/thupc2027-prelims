#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using i128 = __int128;
using ui = unsigned int;
using ull = unsigned long long;
using u128 = unsigned __int128;
using ld = long double;
using pii = pair<int, int>;
const int MAXN = 2e5 + 5;

template<typename T> T lowbit(T x) { return x & -x; }
template<typename T> void chkMin(T &x, T y) { x = y < x ? y : x; }
template<typename T> void chkMax(T &x, T y) { x = x < y ? y : x; }
constexpr int lg2(ui x) { return 31 ^ __builtin_clz(x); }
constexpr int lg2(ull x) { return 63 ^ __builtin_clzll(x); }

/*
x<60
y<38
*/

int tc, n, x[MAXN], y[MAXN], dp[38];
ll a[MAXN];
vector<int> buc[60][38];

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];

	ll sum = accumulate(a + 1, a + n + 1, 0ll);
	for (int i = 1; i <= n; ++i) {
		if (sum % a[i]) {
			cout << "No\n";
			return;
		}

		x[i] = y[i] = 0;
		ll v = sum / a[i];
		while (~v & 1) {
			v >>= 1;
			++x[i];
		}
		while (v % 3 == 0) {
			v /= 3;
			++y[i];
		}

		if (v > 1) {
			cout << "No\n";
			return;
		}
	}

	int mxx = *max_element(x + 1, x + n + 1), mxy = *max_element(y + 1, y + n + 1);
	for (int i = 0; i <= mxx; ++i) {
		for (int j = 0; j <= mxy; ++j) {
			buc[i][j].clear();
		}
	}
	for (int i = 1; i <= n; ++i) buc[x[i]][y[i]].emplace_back(i);

	vector<tuple<int, int, int>> oper;

	auto op3 = [&](int i, int j) {
		int x1 = buc[i][j].back();
		buc[i][j].pop_back();
		int x2 = buc[i][j].back();
		buc[i][j].pop_back();
		int x3 = buc[i][j].back();
		buc[i][j].pop_back();
		oper.emplace_back(x1, x2, x3);
		buc[i][j - 1].emplace_back(min({x1, x2, x3}));
	};

	auto op2 = [&](int i, int j) {
		int x1 = buc[i][j].back();
		buc[i][j].pop_back();
		int x2 = buc[i][j].back();
		buc[i][j].pop_back();
		oper.emplace_back(x1, x2, 0);
		buc[i - 1][j].emplace_back(min(x1, x2));
	};

	for (int i = mxx; i; --i) {
		for (int j = 0; j <= mxy; ++j) {
			int d = (int)buc[i][j].size() - (!j ? 0 : dp[j - 1]) * 3;
			dp[j] = d < 0 ? -d : d & 1;
			if (dp[j] > n) {
				cout << "No\n";
				return;
			}
		}
		if (dp[mxy]) {
			cout << "No\n";
			return;
		}
		for (int j = mxy; j >= 0; --j) {
			if (j) {
				for (int _ = 0; _ < dp[j - 1]; ++_) op3(i, j);
			}
			while (!buc[i][j].empty()) op2(i, j);
		}
	}
	for (int j = mxy; j; --j) {
		if (buc[0][j].size() % 3) {
			cout << "No\n";
			return;
		}
		while (!buc[0][j].empty()) op3(0, j);
	}

	if (buc[0][0].size() != 1) {
		cout << "No\n";
		return;
	}

	cout << "Yes\n";
	cout << oper.size() << '\n';
	for (auto [x1, x2, x3] : oper) {
		if (!x3) cout << "2 " << x1 << ' ' << x2 << '\n';
		else cout << "3 " << x1 << ' ' << x2 << ' ' << x3 << '\n';
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> tc;
	while (tc--) solve();
	
	return 0;
}