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
	if (n & 1) {
		vector<pii> ve;
		ve.push_back({1, n / 2});
		ve.push_back({n / 2 + 2, n});
		for (int l = 2, r = n - 1; l <= n / 2 + 1; l ++, r --) {
			ve.push_back({l, r});
		}
		
		cout << ve.size() << endl;
		for (pii x : ve) cout << x.first << ' ' << x.second << endl;
		
		string s;
		cin >> s;
		if (s[0] == '1') {
			int i = 1;
			while (i < n / 2 && s[i + 1] == '1') i ++;
			cout << i;
			return ;
		}
		else if (s[1] == '1') {
			int i = 1;
			while (i < n / 2 && s[i + 1] == '1') i ++;
			cout << n - i + 1;
			return ;
		}
		else {
			cout << n / 2 + 1;
			return ;
		}
	}
	else {
		vector<pii> ve;
		ve.push_back({1, n / 2});
		ve.push_back({n / 2 + 1, n});
		for (int l = 2, r = n - 1; l <= n / 2; l ++, r --) {
			ve.push_back({l, r});
		}
		
		cout << ve.size() << endl;
		for (pii x : ve) cout << x.first << ' ' << x.second << endl;
		
		string s;
		cin >> s;
		if (s[0] == '1') {
			int i = 1;
			while (i < n / 2 && s[i + 1] == '1') i ++;
			cout << i;
			return ;
		}
		if (s[1] == '1') {
			int i = 1;
			while (i < n / 2 && s[i + 1] == '1') i ++;
			cout << n - i + 1;
			return ;
		}
	}
}

signed main() {
//	init();
	
	int T = 1;
//	cin >> T;
	while (T --) solve();
	
	return 0;
}