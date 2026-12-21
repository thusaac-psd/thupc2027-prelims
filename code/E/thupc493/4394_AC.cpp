#include <bits/stdc++.h>
using namespace std;
//#define int long long
int n; string s;
int main() {
	//freopen(".in", "r", stdin);
	//freopen(".out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	int len = (n + 1) / 2;
	cout << len << endl;
	for (int i = 2; i <= len + 1; i++)
		cout << i << ' ' << min(i + len - 1, n) << endl;
	cin >> s, s = ' ' + s;
	if (s[len] == '0') for (int i = 1; i <= len; i++) {
		if (s[i] == '0') { cout << i << endl; return 0; }
	} else for (int i = 1; i <= len; i++)
		if (s[i] == '1') { cout << i + len << endl; return 0; }
	return 0;
}