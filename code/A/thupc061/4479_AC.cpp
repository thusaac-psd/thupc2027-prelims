#include <bits/stdc++.h>
#define ll long long
#define ud unsigned
#define ull ud ll
#define db double
#define fr(x)                      \
	freopen(#x ".in", "r", stdin); \
	freopen(#x ".out", "w", stdout)
using namespace std;
const ud MAX = 128;
// 或许可转换当且仅当
// 二者之间至少共有一个字母或二者都存在一个字母出现过两次
// 二者长度之差为偶数
string x, y;
ud a[MAX], b[MAX];
ud t;
bool ans;
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--)
	{
		memset(a, 0, sizeof a);
		memset(b, 0, sizeof b);
		cin >> x >> y;
		for (auto &i : x)
			a[i]++;
		for (auto &i : y)
			b[i]++;
		ans = !(abs(int(x.size()) - int(y.size())) & 1);
		for (ud i = 'a'; i <= 'z'; ++i)
		{
			if (!((a[i] & 1) == (b[i] & 1)))
				ans = 0;
		}
		// cout << '\n'
		//  << abs(int(x.size()) - int(y.size())) << '\n';
		if (ans)
			cout << 1;
		else
			cout << 0;
	}
}