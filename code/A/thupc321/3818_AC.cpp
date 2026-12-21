#include <bits/stdc++.h>
using namespace std;
int cnt[256];
signed main()
{
	ios::sync_with_stdio(0), cin.tie(0);
	int T;
	cin >> T;
	while (T--)
	{
		memset(cnt, 0, sizeof cnt);
		string s;
		cin >> s;
		for (int i = 0; i < s.size(); i++) cnt[s[i]]++;
		string t;
		cin >> t;
		for (int i = 0; i < t.size(); i++) cnt[t[i]]++;
		int flag = 1;
		for (int i = 'a'; i <= 'z'; i++) if (cnt[i] & 1) flag = 0;
		cout << flag;
	}
	return 0;
}
