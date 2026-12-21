#include <bits/stdc++.h>
using namespace std;
//#define int long long
#define chline cout.flush()
const int Maxn = 1e5;
bool check[Maxn];

void q(int a, int b) {
	cout << a << " " << b << '\n';
	chline;
	return;
}

void inp(int m) {
	char x;
	for (int i = 1; i <= m; i++) {
		cin >> x;
		if (x == '1') {
			check[i] = 1;
		} else {
			check[i] = 0;
		}
	}
	return;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin >> n;
	if (n == 2) {
		cout << 1 << "\n";
		chline;
		q(1, 1);
		inp(1);
		if (check[1]) {
			cout << 1;
		} else {
			cout << 2;
		}
		cout << "\n";
		chline;
		return 0;
	}
	if (n == 3 || n == 4) {
		cout << 2 << "\n";
		chline;
		q(1, 2);
		q(2, 3);
		inp(2);
		if (check[1] && check[2] == 0) {
			cout << 1;
		} else if (check[1] && check[2]) {
			cout << 2;
		} else if (check[1] == 0 && check[2]) {
			cout << 3;
		} else {
			cout << 4;
		}
		cout << '\n';
		chline;
		return 0;
	}
	int m = ceil(n / 2.0);
	cout << m << '\n';
	chline;
	q(1, (n - 1 ) / 2);
	q((n - 1 ) / 2 + 2, (n - 1) / 2 * 2 + 1);
	for (int l = (n - 1 ) / 2, r = (n - 1 ) / 2 + 2; l > 1 && r < n; l--, r++) {
		q(l, r);
	}
	inp(m);
	if (check[1] == 0 && check[2] == 0) {
		if (check[3]) {
			cout << (n - 1 ) / 2 + 1;
		} else {
			cout << n;
		}
	} else if (check[1]) {
		bool flag = 1;
		int ans = (n - 1 ) / 2;
		for (int i = 3; i <= m; i++, ans--) {
			if (check[i]) {
				cout << ans;
				flag = 0;
				break;
			}
		}
		if (flag) {
			cout << 1;
		}
	} else {
		bool flag = 1;
		int ans = (n - 1 ) / 2 + 2;
		for (int i = 3; i <= m; i++, ans++) {
			if (check[i]) {
				cout << ans;
				flag = 0;
				break;
			}
		}
		if (flag) {
			cout << (n - 1) / 2 * 2 + 1;
		}

	}
	chline;
	return 0;
}