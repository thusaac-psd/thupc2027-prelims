#include <bits/stdc++.h>
using namespace std;



int n, a[2][100005], cnt;

void sol(int l, int r) {
	if (r - l < 2)
		return;
	int mid = (l + r) / 2;
	a[0][cnt] = (l + mid) / 2 + 1;
	a[1][cnt] = (mid + 1 + r) / 2;
	cnt++;
	sol(l, mid);
	sol(mid + 1, r);
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	a[0][0] = 1, a[1][0] = (n + 1) / 2;
	cnt++;
	sol(1, n);
	cout << cnt << endl;
	for (int i = 0; i < cnt; i++) {
		cout << a[0][i] << " " << a[1][i] << endl;
	}
	string s;
	cin >> s;
	int l = 1, r = n;
	for (int i = 0; i < cnt; i++) {
		char v = s[i];
		if (v == '0') {
			if (l <= a[0][i])
				r = min(r, a[0][i] - 1);
			else if (r >= a[1][i])
				l = max(l, a[1][i] + 1);
		} else {
			r = min(r, a[1][i]);
			l = max(l, a[0][i]);
		}
	}
	cout << l << endl;
	return 0;
}