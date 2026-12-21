#include <bits/stdc++.h>
using namespace std;
//#define int long long
bool ch[30];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while (T--) {
		string a, b;
		cin >> a;
		cin >> b;
		int lena = a.size(), lenb = b.size();
		for (int i = 0; i <= 27; i++) {
			ch[i] = false;
		}
		for (int i = 0; i < lena; i++) {
			ch[a[i] - 'a'] ^= 1;
		}
		for (int i = 0; i < lenb; i++) {
			ch[b[i] - 'a'] ^= 1;
		}
		int ans = true;
		for (int i = 0; i <= 25; i++) {
			if (ch[i] == 1) {
				ans = false;
				ch[i] = 0;
			}
		}
		if (ans) {
			cout << 1;
		} else {
			cout << 0;
		}

	}
	return 0;
}
