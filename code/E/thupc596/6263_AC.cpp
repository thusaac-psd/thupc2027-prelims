#include<bits/stdc++.h>
using namespace std;
int n,ans;
string s;
int main()
{
	cin>>n;
	int l=n/2;
	if(n%2==1)
	{
		l++;
	}
	cout<<l<<endl;
	cout<<1<<" "<<l<<endl;
	for(int i=2,j=n-1;i<=j;i++,j--)
	{
		cout<<i<<" "<<j<<endl;
	}
	cin>>s;
	if(s[0]=='1')
	{
		ans=1;
		for(int i=1;i<s.size();i++)
		{
			if(s[i]=='0')
			{
				break;
			}
			ans++;
		}
	}
	else
	{
		ans=n/2;
		ans++;
		for(int i=s.size()-1;i>=1;i--)
		{
			if(s[i]=='1')
			{
				break;
			}
			ans++;
		}		
	}
	cout<<ans<<endl;
	return 0;
}