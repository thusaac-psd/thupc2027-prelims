
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// #define int long long
const int mod = 998244353;
const int maxn = 2e5 + 5;
int n, m;
signed main() {
    // freopen("e.in", "r", stdin);
    // freopen("e.out", "w", stdout);
	cin >> n;
	m = (n + 1) / 2;
	cout << m << endl;
	for (int i = 1; i <= m; i++) {
		cout << i << " " << i + m - 1 << endl;
	}
	string s;
	cin >> s;
	int cnt = 0;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == '1') {
			++cnt;
		}
	}
	
	if (s[0] == '1') cout << cnt << endl;
	else cout << 2 * m - cnt << endl;
    return 0;
}
