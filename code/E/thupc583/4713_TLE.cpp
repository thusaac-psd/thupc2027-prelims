#include <bits/stdc++.h>
#define rep(i, x, y) for(int i = x; i <= y; i++)
#define per(i, x, y) for(int i = x; i >= y; i--)
#define chkmax(x, y) ((x) = (x) > (y) ? (x) : (y))
#define chkmin(x, y) ((x) = (x) < (y) ? (x) : (y))
#define pb push_back
#define int long long
using namespace std;

const int MAXN = 1e5 + 5;

int n;
vector<array<int, 2>> sol;
bool res[MAXN]; char  ch;

signed main(){
#ifndef ONLINE_JUDGE
	// freopen(".in", "r", stdin);
#endif
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> n;	
	if (n & 1) {
		cout << n / 2 + 1 << endl;
		rep(i, 1, n / 2) {
			cout << i << ' ' << i + n / 2 - 1 << endl;
		}
		cerr << n << ' ' << n << endl;

		rep(i, 1, n / 2 + 1) cin >> ch, res[i] = ch - '0';
		int c[2] = {0, 0};
		rep(i, 1, n / 2) c[res[i]]++;
		if (res[n / 2 + 1]) {
			cout << n << endl, exit(0);
		}
		n--;
		if (c[0] == n / 2) {
			cout << n << endl;
			exit(0);
		} 
		if (c[1] == n / 2) {
			cout << n / 2 << endl;
			exit(0);
		}
		if (res[1] == 1) {
			int p = 1;
			rep(i, 1, n / 2) if (res[i] == 1) p = i;
			cout << p << endl;
		} else {
			int p = 1;
			rep(i, 1, n / 2) if (res[i] == 0) p = i;
			cout << n / 2 + p << endl;
		}
	} else {
		cout << n / 2 << endl;
		rep(i, 1, n / 2) {
			cout << i << ' ' << i + n / 2 - 1 << endl;
		}
		rep(i, 1, n / 2) cin >> ch, res[i] = ch - '0';
		int c[2] = {0, 0};
		rep(i, 1, n / 2) c[res[i]]++;
		if (c[0] == n / 2) {
			cout << n << endl;
			exit(0);
		} 
		if (c[1] == n / 2) {
			cout << n / 2 << endl;
			exit(0);
		}
		if (res[1] == 1) {
			int p = 1;
			rep(i, 1, n / 2) if (res[i] == 1) p = i;
			cout << p << endl;
		} else {
			int p = 1;
			rep(i, 1, n / 2) if (res[i] == 0) p = i;
			cout << n / 2 + p << endl;
		}
	}
	return 0;
}