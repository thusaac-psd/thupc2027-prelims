#include <bits/stdc++.h>
#define FASTIO ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#define int ll
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 2e5 + 5;
bool __st__;
bool __ed__;
void PrintMemUse() { cerr << (&__st__ - &__ed__ - 1) / 1048576.0 << '\n'; }
signed main()
{
	FASTIO;
	int n;
	cin >> n;
	cout << (n + 1) / 2 << endl;
	int len = (n + 1) / 2;
	if (n & 1)
	{
		for (int i = 1; i + len - 1 <= n; i++)
			cout << i << ' ' << i + len - 1 << '\n';
		cout.flush();
	}
	else
	{
		for (int i = 1; i <= n / 2; i++)
			cout << i << ' ' << i + len - 1 << '\n';
		cout.flush();
	}
	string s;
	cin >> s;
	int l = -1, r = -1;
	for (int i = 1; i <= len; i++)
	{
		if (s[i - 1] == '1')
		{
			if (l == -1) l = i;
			r = i;
		}
	}
	if (l == -1 && r == -1)
	{
		cout << n << endl;
		return 0;
	}
	int xl = 1, xr = 0;
	for (int i = 1; i <= n; i++)
	{
		xr++;
		xr = min(xr, len);
		if (i - xl + 1 > len)
			xl++;
		if (l == xl && r == xr)
		{
			cout << i << endl;
			return 0;
		}
	}
	assert(false);
	return 0;
}