#include <bits/stdc++.h>
using namespace std;

int n, m, cnt;
struct node {
	int l, r;
};

node q[100005];
int ans[100005];

void solve (int l, int r) {
	if (r - l + 1 <= 2) {
		return;
	}
	if (r - l + 1 == 3) {
		q[++cnt].l = q[cnt].r = (l + r) / 2;
		return;
	}
	int mid = (l + r - 1) / 2;
	int L = (mid + l + 1) / 2;
	int R = (r + mid) / 2;
	q[++cnt].l = L;
	q[cnt].r = R;
	solve(l, mid);
	solve(mid + 1, r);
}

int main () {
	cin >> n;
	int l = 1, r = n;
	q[1].l = 1, q[1].r = n / 2;
	cnt = 1;
	solve(1, n);
	m = cnt;
	cout << m << "\n";
	cout.flush();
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