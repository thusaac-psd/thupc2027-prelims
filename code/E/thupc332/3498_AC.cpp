#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n;
	cin>>n;
	if(!(n&1))
	{
		cout<<n/2<<'\n';
		for(int i=1;i<=n/2;i++)
		{
			cout<<i<<' '<<i+(n/2)-1<<'\n';
		}
		string s;
		cin>>s;
		for(int i=1;i<n/2;i++)
		{
			if(s[i-1]!=s[i])
			{
				if(s[i]=='1') cout<<i+(n/2)<<'\n';
				else cout<<i<<'\n';
				return 0;
			}
		}
		if(s[0]=='1') cout<<n/2<<'\n';
		else cout<<n<<'\n';
	}
	else
	{
		if(n==1)
		{
			cout<<0<<'\n';
			string s;
			cin>>s;
			cout<<1<<'\n';
			return 0;
		}
		cout<<(n+1)/2<<'\n';
		for(int i=1;i<=(n+1)/2;i++)
		{
			cout<<i<<' '<<i+(n+1)/2-1<<'\n';
		}
		string s;
		cin>>s;
		for(int i=1;i<(n+1)/2;i++)
		{
			if(s[i-1]!=s[i])
			{
				if(s[i]=='1') cout<<i+((n+1)/2)<<'\n';
				else cout<<i<<'\n';
				return 0;
			}
		}
		cout<<(n+1)/2<<'\n';
	}
	return 0;
}
