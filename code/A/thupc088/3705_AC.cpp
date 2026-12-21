#include<bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;
int T; string A, B;
signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while (T --) {
		cin >> A >> B;
		int cnta[26], cntb[26];
		memset(cnta, 0, sizeof(cnta)), memset(cntb, 0, sizeof(cntb));
		for (int c : A) cnta[c - 'a'] ^= 1;
		for (int c : B) cnta[c - 'a'] ^= 1;
		int cnt = 0;
		for (int i = 0; i < 26; i ++) cnt += cnta[i];
		cout << (cnt == 0);
	}
	return 0;
} 