#include<iostream>
using namespace std;
char s[100005];
int main()
{
	int n; cin >> n;
	int m = (n + 1) / 2;
	cout << m << endl;
	cout.flush();
	for (int i = 1; i <= m; i++) cout << i << ' ' << i + m - 1 << endl , cout.flush();
	scanf("%s" , s + 1);
	int p = 1;
	while (p <= m && s[p] == '0') p ++;
	if (p == m + 1) cout << n;
	else if (p == 1)
	{
		for (int i = 2; i <= m; i++)
		{
			if (s[i] == '0')
			{
				cout << i - 1;
				return 0;
			}
		}
		cout << m;
	}
	else cout << p + m - 1;
	return 0;
}