#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int n;
	cin >> n;
	
	int m = (n + 1) / 2;
	cout << m << endl;
	for (int i = 1; i <= m; ++i) cout << i << ' ' << i + m - 1 << endl; 

	string A;
	cin >> A;
	
	int l = m + 1, r = 0;
	for (int i = 1; i <= m; ++i) {
		if (A[i - 1] == '1') l = min(l, i), r = max(r, i);
	}
	
	if (!r) cout << n << endl;
	else if (l > 1) cout << l + m - 1 << endl;
	else cout << r << endl;

	return 0;
}