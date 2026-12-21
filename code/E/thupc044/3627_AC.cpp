#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using i128 = __int128;
using ui = unsigned int;
using ull = unsigned long long;
using u128 = unsigned __int128;
using ld = long double;
using pii = pair<int, int>;

template<typename T> T lowbit(T x) { return x & -x; }
template<typename T> void chkMin(T &x, T y) { x = y < x ? y : x; }
template<typename T> void chkMax(T &x, T y) { x = x < y ? y : x; }
constexpr int lg2(ui x) { return 31 ^ __builtin_clz(x); }
constexpr int lg2(ull x) { return 63 ^ __builtin_clzll(x); }

int n;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> n;

	int m = n + 1 >> 1;
	cout << m << endl;
	for (int i = 1; i <= m; ++i) cout << i << ' ' << i + m - 1 << endl;

	string s;
	cin >> s;
	int cnt = 0;
	for (char ch : s) cnt += ch == '1';
	cout << (s[0] == '1' ? cnt : m * 2 - cnt) << endl;
	
	return 0;
}