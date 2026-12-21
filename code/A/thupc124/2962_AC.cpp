#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	while (T--) {
		string s, t;
		cin >> s >> t;
		int p = 0;
		s += t;
		for (char c : s) {
			p ^= 1 << (c - 'a');
		}
		cout << (p == 0);
	}
	return 0;
}