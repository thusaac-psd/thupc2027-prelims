#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 505,M = 1000000007;
int n;
signed main()
{
//	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> n;
	if (!(n&1)) n--;
	cout << n/2+1 << '\n';
	cout.flush();
	for (int l = 1,r = n/2+1; l <= n/2+1; l++,r++) cout << l << ' ' << r << '\n',cout.flush();
	string a;
	cin >> a;
	bool t = 0;
	for (int i = 0; i < n/2+1; i++)
	{
		if (a[i] == '1') t = 1;
	}
	if (!t)
	{
		cout << n+1;
		cout.flush();
		return 0;
	}
	if (a[0] == '1')
	{
		int ans = 0;
		for (int i = 0; i < n/2+1; i++)
			if (a[i] == '1') ans++;
		cout << ans;
	}
	else
	{
		int ans = n/2+1;
		for (int i = 0; i < n/2+1; i++)
			if (a[i] == '0') ans++;
		cout << ans;
	}	
	cout.flush();
	return 0;
}