#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int T,len1,len2,ans[N];
bool flag,cnt1[26],cnt2[26];
string s1,s2;
int main()
{
	cin>>T;
	for(int t=1;t<=T;t++)
	{
		cin>>s1>>s2;
		len1=s1.size();
		len2=s2.size();
		if((len1&1)!=(len2&1))
		{
			ans[t]=0;
			continue;
		}
		for(int i=0;i<26;i++)
		{
			cnt1[i]=0;
			cnt2[i]=0;
		}
		for(int i=0;i<len1;i++)
		{
			cnt1[s1[i]-'a']^=1;
		}
		for(int i=0;i<len2;i++)
		{
			cnt2[s2[i]-'a']^=1;
		}
		flag=0;
		for(int i=0;i<26;i++)
		{
			if((cnt1[i]&1)!=(cnt2[i]&1))
			{
				ans[t]=0;
				flag=1;
				break;
			}
		}
		if(!flag)
		{
			ans[t]=1;	
		}
	}
	for(int i=1;i<=T;i++)
	{
		cout<<ans[i];
	}
	return 0;
}