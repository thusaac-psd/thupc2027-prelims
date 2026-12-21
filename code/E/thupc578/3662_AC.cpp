#include <bits/stdc++.h>
#include <cassert>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
#define scanf(...) assert(scanf(__VA_ARGS__))
using namespace std;

using ll = long long;
using ull = unsigned long long;
using i128 = __int128_t;

mt19937 rd(chrono::steady_clock().now().time_since_epoch().count());
mt19937_64 rdll(chrono::steady_clock().now().time_since_epoch().count());

const int N = 1e5 + 5;

int n;

int sum[N];

int main() {
#ifdef LOCAL
	assert(freopen("test.in", "r", stdin));
	assert(freopen("test.out", "w", stdout));
#endif

	// cin.tie(0)->sync_with_stdio(0);

	cin >> n;
	int mid = (n + 1) >> 1;
	vector<pair<int, int>> vec;
	vec.emplace_back(1, mid);
	int l = mid, r = mid + 1;
	while (l > 1 || r < n) {
		vec.emplace_back(l, r);
		--l, ++r;
	}
	cout << vec.size() << '\n';
	for (auto [l, r] : vec) {
		cout << l << ' ' << r << '\n';
	}
	fflush(stdout);

	string s;
	cin >> s;
	int m = s.size();
	for (int i = 0; i < m; ++i) {
		auto [l, r] = vec[i];
		if (s[i] == '1') {
			++sum[l], --sum[r + 1];
		} else {
			++sum[1], --sum[l], ++sum[r + 1];
		}
	}

	for (int i = 1; i <= n; ++i) {
		sum[i] += sum[i - 1];
		// cout << i << ' ' << sum[i] << '\n';
		if (sum[i] == m) {
			cout << i << endl;
			break;
		}
	}

	return 0;
}