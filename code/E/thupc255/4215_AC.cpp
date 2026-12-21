#include <bits/stdc++.h>
using namespace std;

int n, m;
int res[100010];
string st;

int main()
{
	// freopen("e.in", "r", stdin);
	// freopen("e.out", "w", stdout);
	cin >> n;
	m = (n + 1) >> 1;
	cout << m << "\n";
	for (int i = 1; i <= m; ++i) cout << i << " " << min(i + m - 1, n) << "\n";
	cout.flush();
	cin >> st;
	for (int i = 1; i <= m; ++i) res[i] = st[i - 1] - '0';
	if (res[1]) {
		int ans = m;
		for (int i = 2; i <= m; ++i) if (!res[i]) {ans = i - 1; break;}
		cout << ans << "\n";
		cout.flush();
	}
	else {
		int ans = n;
		for (int i = 2; i <= m; ++i) if (res[i]) {ans = m + i - 1; break;}
		cout << ans << "\n";
		cout.flush();
	}
	return 0;
}