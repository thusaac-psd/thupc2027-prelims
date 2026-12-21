#include<bits/stdc++.h>
using namespace std;
int s[30],ss[30];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--)
	{
		for(int i=0;i<30;i++)s[i]=ss[i]=0;
		string a,b;
		cin>>a>>b;
		int la=a.size(),lb=b.size();
		if(la%2!=lb%2)
		{
			cout<<0;
			continue;
		}
		
		for(int i=0;i<la;i++)
		{
			s[a[i]-'a'+1]++;
		}
		for(int i=0;i<lb;i++)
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
