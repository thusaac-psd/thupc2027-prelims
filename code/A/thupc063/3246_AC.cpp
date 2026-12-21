#include<bits/stdc++.h>
using namespace std;
int cnts[30],cntt[30];
int main()
{
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		memset(cnts,0,sizeof(cnts));
		memset(cntt,0,sizeof(cntt));
		bool flag=true;
		string s,t;
		cin>>s>>t;
		for(int j=0;j<s.size();j++)
		{
			cnts[(int)(s[j]-'a')]++;
		}
		for(int j=0;j<t.size();j++)
		{
			cntt[(int)(t[j]-'a')]++;
		}
		for(int j=0;j<26;j++)
		{
			if(abs(cnts[j]-cntt[j])%2!=0)
			{
				flag=false;
				break;
			}
		}
		if(flag)
		{
			cout<<1;
			continue;
		}
		cout<<0;
	}
	return 0;
}