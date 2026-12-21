#include <iostream>
#include <vector>
using namespace std;
#define il inline
#define cstex constexpr
#define endl '\n'
using pii = pair<int, int>;
cstex int K = 17, N = 1 << K;
int n, a[N]; vector<pii> v[K];
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n; for (int i = 0; i < n; i++) a[i] = i ^ (i >> 1);
	for (int i = K - 1; ~i; i--) {
		for (int l = 0, r; l < n; l = r + 1) {
			for (r = l; r + 1 < n && (a[l] >> i & 1) == (a[r + 1] >> i & 1); r++);
			if (a[l] >> i & 1) v[i].emplace_back(l, r);
		}
	}
	int cnt = 0;
	for (int i = K - 1; ~i; i--) cnt += v[i].size();
	cout << cnt << endl;
	for (int i = K - 1; ~i; i--) for (pii j : v[i])
		cout << j.first + 1 << ' ' << j.second + 1 << endl;
	cout << flush;
	int res = 0, ans = 0;
	for (int i = K - 1; ~i; i--) {
		bool t = false; int len = v[i].size(); char ch;
		for (int j = 0; j < len; j++) cin >> ch, t |= ch == '1';
		if (t) res |= 1 << i;
	}
	while (res) ans ^= res, res >>= 1;
	cout << ans + 1 << endl;
	return 0;
}
