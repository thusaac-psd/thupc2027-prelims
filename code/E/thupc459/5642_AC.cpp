#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf 1e18
#define MOD 998244353
#define L(i,a,b) for(int i=a; i<=b; i++)
// #define MOD 1000000007
#define bint __int128
void solve()
{
	int n;
	cin >> n;
	int m = (n+1)/2;
	cout << m << endl;
	cout << 1 << " " << n/2 << endl;
	L(i,2,m) {
		cout << i << " " << n-i+1 << endl;
	}
	string s;
	cin >> s;
	s = " "+s;
	bool pre = s[1]=='1';
	L(i,2,m) {
		if (s[i] == '0') {
			if (pre) cout << i-1;
			else cout << n-i+2;
			return;
		}
	}
	if (n%2) {
		cout << (n+1)/2;
	} else {
		if (pre) cout << n/2;
		else cout << n/2+1;
	}
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;
	// cin>>T;
	while(T--){
		solve();
	}
	return 0;
}