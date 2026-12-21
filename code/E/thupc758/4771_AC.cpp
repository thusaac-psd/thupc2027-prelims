#include <bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int t[200100];

signed main() {
	int n;
	cin >> n;
	cout << (n + 1) / 2 << '\n';
	for (int i = 1; i <= (n + 1) / 2; i++) {
		cout << i << " " << i + n / 2 - 1 << "\n";
	}
	string s;
	cin >> s;
	for (int i = 1; i <= (n + 1) / 2; i++) {
		if (s[i - 1] == '0') {
			t[i]++, t[i + n / 2]--;
		}
		else {
			t[1]++, t[i]--, t[i + n / 2]++;
		}
	}
	for (int i = 1; i <= n; i++) {
		t[i] += t[i - 1];
		if (t[i] == 0) {
			cout << i << '\n';
			return 0;
		}
	}
	return 0;
}