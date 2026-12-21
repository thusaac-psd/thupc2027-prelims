#include<bits/stdc++.h>
using namespace std;
int n;
string s;
bool flag;
int main()
{
	cin>>n;
	if(n&1)
	{
		cout<<(n>>1)+1<<'\n';
		cout.flush();
		flag=1;
		n--;
	}
	else
	{
		cout<<(n>>1)<<'\n';
		cout.flush();
	}
	cout<<1<<' '<<(n>>1)<<'\n';
	cout.flush();
	for(int i=(n>>1);i>=2;i--)
	{
		cout<<i<<' '<<n-i+1<<'\n';
		cout.flush();
	}
	if(flag)
	{
		cout<<n+1<<' '<<n+1<<'\n';
		cout.flush();
	}
	cin>>s;
	if(flag&&s[(n>>1)+1]=='1')
	{
		cout<<n+1<<'\n';
		cout.flush();
		return 0;
	}
	for(int i=1;i<=(n>>1)-1;i++)
	{
		if(s[i]=='1')
		{
			if(s[0]=='1')
			{
				cout<<(n>>1)-i+1<<'\n';
				cout.flush();
				return 0;
			}
			else
			{
				cout<<(n>>1)+i<<'\n';
				cout.flush();
				return 0;
			}
		}
	}
	if(s[0]=='1')
	{
		cout<<1<<'\n';
		cout.flush();
	}
	else
	{
		cout<<n<<'\n';
		cout.flush();
	}
	return 0;
}