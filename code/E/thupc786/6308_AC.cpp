#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 1e5 + 10;
int n, m, ans;
int l[maxn], r[maxn], pos[30];
string A;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n, m = (n + 1) / 2;
	l[1] = 1, r[1] = 2;
	for (int i = 2; i <= m - 1; i++) l[i] = 2 * i - 2, r[i] = 2 * i;
	l[m] = 2 * m - 2, r[m] = 2 * m - 1;
	if (m == 1) l[m] = 1;
	cout << m << "\n";
	for (int i = 1; i <= m; i++) cout << l[i] << " " << r[i] << "\n";
	cout.flush();
	cin >> A;
	int cnt = 0;
	for (int i = 1; i <= m; i++) if (A[i - 1] == '1') pos[++cnt] = i;
	if (cnt == 0) ans = 2 * m;
	else if (cnt == 1) ans = 2 * pos[1] - 1;
	else ans = 2 * pos[1];
	cout << ans << "\n";
	cout.flush();
	return 0;
}