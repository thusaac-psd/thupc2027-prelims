#include <bits/stdc++.h>
using namespace std;
void solve()
{
	string a,b;
	cin >> a >> b;
	int cnt[200]={};
	for(auto t:a) ++cnt[t];
	for(auto t:b) ++cnt[t];
	int flag=0;
	for(int i=0;i<=150;i++)
	{
		if(cnt[i]%2) flag=1;
	}
	cout << !flag;
}
signed main()
{
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}