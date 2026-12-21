#include<bits/stdc++.h>
using namespace std;
const int N=1e6+9;
int T;
int num[26];
string s,t;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>s>>t;
		memset(num,0,sizeof(num));
		for(auto u:s)
		{
			num[u-'a']++;
		}
		for(auto u:t)
		num[u-'a']--;
		int now=0;
		for(int i=0;i<26;i++)
		now|=num[i];
		if(now&1)
		cout<<0;
		else
		cout<<1;
	}
	return 0;
}