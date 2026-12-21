#include <bits/stdc++.h>
#define ll long long
#define ud unsigned
#define ull ud ll
#define db double
#define fr(x)                      \
	freopen(#x ".in", "r", stdin); \
	freopen(#x ".out", "w", stdout)
using namespace std;
const ud MAX = 1.1e5, inf = 0x3f3f3f3f;
/*
使用长度为x的区间来覆盖长度为n的区间
需要y个
y=max(n-x+1,x);
*/
ud n;
ud x, y = inf;
string res;
ud ans;
int main()
{
	// ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> n;
	n--;
	for (ud i = 1; i <= n; ++i)
	{
		if (max(n - i + 1, i) < y)
			y = max(n - i + 1, i), x = i;
		// cout << "\nx:" << x << "\ty:" << y << "\ti:" << i<<"\tn:"<<n;
	}
	cout << y << '\n';
	for (ud i = 1; i <= y; ++i)
		cout << i << ' ' << i + x - 1 << '\n';
	cin >> res;
	res = "0" + res;
	ans = ++n;
	if (res[1] == '1')
		for (ud i = y; i >= 1; --i)
		{
			if (res[i] == '1')
			{
				ans = i;
				break;
			}
		}
	else
		for (ud i = 2; i <= y; ++i)
		{
			if (res[i] == '1')
			{
				ans = i + x - 1;
				break;
			}
		}
	cout << ans;
}