#include <bits/stdc++.h>
using namespace std;



int n, a[2][100005], cnt;
int val[100005];

void sol(int l, int r) {
	if (r - l < 2)
		return;
	int mid = (l + r) / 2;
	mid = l - 1 + val[mid - l + 1];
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
	val[1] = 1;
	for (int i = 2; i <= 100000; i++) {
		val[i] = val[i - 1];
		if (val[i] < i)
			val[i] *= 2;
	}
	cin >> n;
	int mid = (n + 1) / 2;
	a[0][0] = 1, a[1][0] = val[mid];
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
			if (l < a[0][i])
				r = min(r, a[0][i] - 1);
			else if (r > a[1][i])
				l = max(l, a[1][i] + 1);
		} else {
			r = min(r, a[1][i]);
			l = max(l, a[0][i]);
		}
	}
	cout << l << endl;
	return 0;
}


//1 8
//5 10
//10 11
//3 6
//2 3
//6 7

