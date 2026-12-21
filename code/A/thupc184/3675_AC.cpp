#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,t[30],tt[30];
string a,b;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while(T--)
	{
		cin >> a >> b;
		memset(t,0,sizeof(t));
		memset(tt,0,sizeof(tt));
		for(int i = 0;i < a.size();i++) t[a[i]-'a']++;
		for(int i = 0;i < b.size();i++) tt[b[i]-'a']++;
		bool flag = 1;
		for(int i = 0;i < 26;i++) flag &= (t[i]%2 == tt[i]%2);
		cout << flag;
	}
	return 0;
}