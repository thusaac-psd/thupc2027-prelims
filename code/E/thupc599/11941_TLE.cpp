#include<bits/stdc++.h>
using namespace std;
int main()
{
	//freopen("input.in","r",stdin);
	//freopen("output.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin>>n;
	if(n<=2)
	{
		cout<<"1\n1";
		cout.flush();
		int a;
		cin>>a;
		if(a)
		{
			cout<<1;
			cout.flush();
		}
		else
		{
			cout<<2;
			cout.flush();
		}
	}
	else if(n<=4)
	{
		cout<<"2\n1 2\n2 3";
		cout.flush();
		string s;
		cin>>s;
		if(s[0]==1)
		{
			if(s[1]==1)
			{
				cout<<2;
				cout.flush();
			}
			else
			{
				cout<<1;
				cout.flush();
			}
		}
		else if(s[1]==1)
		{
			cout<<3;
			cout.flush();
		}
		else
		{
			cout<<4;
			cout.flush();
		}
	}
	else
	{
		int m=(n+1)/2;
		cout<<m<<"\n";
		cout.flush(); 
		for(int i=1;i<=m;i++)
		{
			if(i==1)
			{
				cout<<1<<" "<<2<<"\n";
				cout.flush(); 
			}
			else if(i==m)
			{
				cout<<2*(i-1)<<" "<<2*i-1<<"\n";
				cout.flush();
			}
			else
			{
				cout<<2*(i-1)<<" "<<2*i<<"\n";
				cout.flush();
			}
		}
		string s;
		cin>>s;
		s=" "+s;
		int p=s.find('1');
		if(p==-1)
		{
			cout<<n;
			cout.flush();
		}
		else if(p==m)
		{
			if(n&1)
			{
				cout<<n;
				cout.flush();
			}
			else
			{
				cout<<n-1;
				cout.flush();
			}
		}
		else
		{
			if(s[p+1]=='1')
			{
				cout<<2*p;
				cout.flush();
			}
			else
			{
				cout<<2*p-1;
				cout.flush();
			}
		}
	}
	return 0;
}
