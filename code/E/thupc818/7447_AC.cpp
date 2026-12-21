#include <bits/stdc++.h>
using namespace std;

int n, m;
struct node {
	int l, r;
};

node q[100005];
int ans[100005];

int main () {
	cin >> n;
	int l = 1, r = n;
	q[1].l = 1, q[1].r = n / 2;
	m = (n + 1) / 2;
	cout << m << "\n";
	cout.flush();
	int L = 2, R = n - 1;
	for (int i = 2; i <= m; ++i) {
		q[i].l = L, q[i].r = R;
		L++;
		R--;
	}
	for (int i = 1; i <= m; ++i) {
		cout << q[i].l << " " << q[i].r << "\n";
		cout.flush();
	}
	string s;
	cin >> s;
	s = "." + s;
	for (int i = 1; i <= m; ++i) {
		if (s[i] == '1') {
			ans[1]++;
			ans[q[i].l]--;
			ans[q[i].r + 1]++;
		} else {
			ans[q[i].l]++;
			ans[q[i].r + 1]--;
		}
	}
	for (int i = 1; i <= n; ++i) {
		ans[i] += ans[i - 1];
	}
	for (int i = 1; i <= n; ++i) {
		if (ans[i] == 0) {
			cout << i;
			cout.flush();
			break;
		}
	}
	return 0;
}