#include<bits/stdc++.h>
#define ll long long
using namespace std;
int T,ch1[277],ch2[277];
string s1,s2;
bool bbb;
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--)
	{
		bbb=0;
		cin>>s1>>s2;
		for(int i='a';i<='z';i++)ch1[i]=ch2[i]=0;
		for(int i=0;i<s1.size();i++)ch1[s1[i]]++;
		for(int i=0;i<s2.size();i++)ch2[s2[i]]++;
		for(int i='a';i<='z';i++)
		{
			if((ch1[i]&1)!=(ch2[i]&1))
			{
				bbb=1;
				break;
			}
		}
		if(bbb)cout<<0;
		else cout<<1;
	}
	return 0;
}