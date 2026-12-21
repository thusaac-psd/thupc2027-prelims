#include <bits/stdc++.h>
using namespace std;
const int N = 1e6 + 5;
int t, n, m, t1[27], t2[27]; char a[N], b[N];
signed main() {
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	cin >> t;
	while(t --) {
		cin >> (a + 1) >> (b + 1);
		n = strlen(a + 1), m = strlen(b + 1);
		if((n & 1) != (m & 1)) cout << '0';
		else {
			for (int i = 0; i < 26; i++) t1[i] = t2[i] = 0;
			for (int i = 1; i <= n; i++) t1[a[i] - 'a'] ++;
			for (int i = 1; i <= m; i++) t2[b[i] - 'a'] ++;
			bool flag = 1;
			for (int i = 0; i < 26; i++) {
				if((t1[i] & 1) != (t2[i] & 1)) {
					flag = 0;
					break;
				}
			}
			if(flag) cout << '1';
			else cout << '0';
		}
	}
	return 0;
}