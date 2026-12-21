#include <bits/stdc++.h>

using namespace std;

int main() {
	int n;
	cin >> n;
	int m = n % 2 ? n : n - 1;
	int step = (m + 1) / 2;
	cout << m - step + 1 << endl;
	for (int i = 1; i + step - 1 <= m; i++)
		cout << i << ' ' << i + step - 1 << endl;
	string res;
	cin >> res;
	if (find(res.begin(), res.end(), '1') == res.end()) {
		cout << n << endl;
		return 0;
	}
	res = " " + res;
	if (res[1] == '0') {
		cout << find(res.begin(), res.end(), '1') - res.begin() + step - 1 << endl;
	} else {
		cout << find(res.begin(), res.end(), '0') - res.begin() - 1 << endl;
	}
	return 0;
}