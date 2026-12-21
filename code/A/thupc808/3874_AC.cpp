#include <bits/stdc++.h>
using namespace std;
int T,cnt[2][345];
string s1,s2;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--)
	{
		bool is=0;
		cin>>s1>>s2;
		for(int i=0;i<26;i++)cnt[0][i]=cnt[1][i]=0;
		for(int i=0;i<s1.size();i++)cnt[0][s1[i]-'a']++;
		for(int i=0;i<s2.size();i++)cnt[1][s2[i]-'a']++;
		for(int i=0;i<26;i++)
		{
			if((cnt[0][i]-cnt[1][i])&1)
			{
				cout<<0;
				is=1;
				break;
			}
		}
		if(!is)cout<<1;
	}
	return 0;
}
