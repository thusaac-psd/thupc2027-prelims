#include <bits/stdc++.h>
#define rep(i, x, y) for(int i = x; i <= y; i++)
#define per(i, x, y) for(int i = x; i >= y; i--)
#define chkmax(x, y) ((x) = (x) > (y) ? (x) : (y))
#define chkmin(x, y) ((x) = (x) < (y) ? (x) : (y))
#define pb push_back
#define int long long
using namespace std;

int T;
string a, b;
int n, m;
int cA[26], cB[26];
void solve() {
	cin >> a >> b;
	memset(cA, 0, sizeof cA);
	memset(cB, 0, sizeof cB);
	n = a.size(), m = b.size();	
	rep(i, 0, n - 1) cA[a[i] - 'a']++;
	rep(i, 0, m - 1) cB[b[i] - 'a']++;
	rep(i, 0, 25) {
		if (abs(cA[i] - cB[i]) % 2 != 0) return void(cout<<0);
	}
	cout << 1;
}

signed main(){
#ifndef ONLINE_JUDGE
	// freopen(".in", "r", stdin);
#endif
	ios::sync_with_stdio(0), cin.tie(0);
	for (cin >> T; T--; solve());
	return 0;
}