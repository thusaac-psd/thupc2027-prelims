#include<bits/stdc++.h>
#define M 100005
using namespace std;
int n, cnt[M];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	vector<pair<int, int> > Q;
	if(n % 2 == 0)
	{
		for(int i = 1; i <= n / 2; i++) Q.push_back({i, i + n / 2 - 1});
	}
	else
	{
		for(int i = 1; i <= (n + 1) / 2; i++) Q.push_back({i, i + (n + 1) / 2 - 1});
	}
	cout << Q.size() << '\n';
	cout.flush();
	for(auto t : Q) cout << t.first << ' ' << t.second << '\n', cout.flush();
	string s;
	cin >> s;
	for(int i = 0; i < Q.size(); i++)
	{
		int l = Q[i].first, r = Q[i].second;
		if(s[i] == '0') cnt[l]++, cnt[r + 1]--;
		else cnt[1]++, cnt[l]--, cnt[r + 1]++, cnt[n + 1]--;
	}
	for(int i = 1; i <= n; i++)
	{
		cnt[i] += cnt[i - 1];
		if(!cnt[i])
		{
			cout << i << '\n';
			cout.flush();
			return 0;
		}
	}
	return 0;
}