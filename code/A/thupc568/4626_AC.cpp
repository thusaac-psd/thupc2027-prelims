#include <iostream>
#include <cmath>
#define ll long long
using namespace std;
const int N = 1e6 + 10;
int T;
string a, b;
int cnt1[30], cnt2[30];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while (T --)
	{
		cin >> a >> b;
		int n = a.size(), m = b.size();
		for (int i = 0; i < 26; i ++) cnt1[i] = cnt2[i] = 0;
		if (n % 2 != m % 2)
		{
			cout << "0";
			continue;
		}
		for (int i = 0; i < n; i ++)
		{
			cnt1[a[i] - 'a'] ++;
		}
		for (int i = 0; i < m; i ++)
		{
			cnt2[b[i] - 'a'] ++;
		}
		int flag = 1;
		for (int i = 0; i < 26; i ++)
		{
			if (abs(cnt1[i] - cnt2[i]) % 2 == 1)
			{
				flag = 0;
				break;
			}
		}
		cout << flag;
	}
	return 0;
}