#include<bits/stdc++.h>
using namespace std;
int s[30],ss[30];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--)
	{
		memset(s,0,sizeof(s));
		memset(ss,0,sizeof(ss));
		string a,b;
		cin>>a>>b;
		
		if(a.size()%2!=b.size()%2)
		{
			cout<<0;
			continue;
		}
		
		for(int i=0;i<a.size();i++)
		{
			s[a[i]-'a'+1]++;
		}
		for(int i=0;i<b.size();i++)
		{
			ss[b[i]-'a'+1]++;
		}
		
		int fl=1;
		for(int i=1;i<=26;i++)
		{
			if(s[i]%2!=ss[i]%2)
			{
				
				fl=0;
				cout<<0;
				break;
			}
		}
		
		if(fl==1)cout<<1;
	}
}
