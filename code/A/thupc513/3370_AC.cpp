#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e6 + 5;

int T;

string a, b;

int cnt1[26], cnt2[26];

signed main() {
	ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	cin >> T;
	while (T -- ) {
		cin >> a >> b;
		memset(cnt1, 0, sizeof(cnt1));
		memset(cnt2, 0, sizeof(cnt2));
		for (char c : a) cnt1[c - 'a'] ^= 1;
		for (char c : b) cnt2[c - 'a'] ^= 1;
		bool is = true;
		for (int i = 0; i < 26; ++ i ) is &= cnt1[i] == cnt2[i];
		if (is) cout << "1";
		else cout << "0"; 
	}
	
	return 0;
} 