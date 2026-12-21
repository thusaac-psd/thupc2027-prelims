#include <bits/stdc++.h>
using namespace std;
int main()
{
	int n;
	cin>>n;
	if(n==2)
	{
		cout<<1<<endl<<1<<' '<<1<<endl;
		int x;
		cin>>x;
		if(x) cout<<1<<endl;
		else cout<<2<<endl;
		return 0;
	}
	if(n&1)
	{
		int m=(n+1)/2;
		cout<<m<<endl;
		for(int i=1;i+m-1<=n;i++) cout<<i<<' '<<i+m-1<<endl;
		string s;
		cin>>s;
		s=' '+s;
		if(s[1]=='1')
		{
			for(int i=2;i+m-1<=n;i++) if(s[i]=='0')
			{
				cout<<i-1<<endl;
				return 0;
			}
			cout<<m<<endl;
			return 0;
		}
		else
		{
			for(int i=2;i+m-1<=n;i++) if(s[i]=='1')
			{
				cout<<i+m-1<<endl;
				return 0;
			}
		}
		return 0;
	}
	else
	{
		int m=(n+1)/2;
		cout<<m<<endl;
		for(int i=1;i+m-1<n;i++) cout<<i<<' '<<i+m-1<<endl;
		string s;
		cin>>s;
		s=' '+s;
		if(s[1]=='1')
		{
			for(int i=2;i+m-1<n;i++) if(s[i]=='0')
			{
				cout<<i-1<<endl;
				return 0;
			}
			cout<<m<<endl;
			return 0;
		}
		else
		{
			for(int i=2;i+m-1<n;i++) if(s[i]=='1')
			{
				cout<<i+m-1<<endl;
				return 0;
			}
			cout<<n<<endl;
		}
		return 0;
	}
}