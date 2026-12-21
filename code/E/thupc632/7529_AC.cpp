#include <bits/stdc++.h>

using namespace std;

using i64 = long long;
using pii = pair<int, int>;

const int N = 1000005;
const int mod = 998244353;

inline void init() {
	ios::sync_with_stdio(0);
	cin.tie(0);
}



void solve() {
	int n;
	cin >> n;
	
	int m = (n + 1) / 2;
	
	cout << m << endl;
	for (int i = 1; i <= m; i++) {
		cout << i << ' ' << i + m - 1 << endl;
	}
	
	string s;
	cin >> s;
	
	if (s[0] == '1') {
		int i = 0;
		while (i < m && s[i] == '1') i ++;
		cout << i << endl;
		return ;
	} else {
		int i = 0;
		while (i < m && s[i] == '0') i ++;
		cout << m + i << endl;
		return ;
	}
}

signed main() {
//	init();
	
	int T = 1;
//	cin >> T;
	while (T --) solve();
	
	return 0;
}