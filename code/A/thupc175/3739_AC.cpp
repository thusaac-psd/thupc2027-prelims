#include<bits/stdc++.h>
using namespace std;
int cnt[26];
int main()
{	
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0); 
	int T;
	cin>>T;
	while(T--)
	{
		string a,b;
		cin>>a>>b;
		for(int i=0;i<26;i++) cnt[i]=0;
		bool flag=1;
		for(int i=0;i<a.size();i++)
		{
			cnt[a[i]-'a']^=1;
		}
		for(int i=0;i<b.size();i++)
			cnt[b[i]-'a']^=1;
		for(int i=0;i<26;i++) flag&=!cnt[i];
		cout<<flag;
	}
	
 } 