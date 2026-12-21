#include <bits/stdc++.h>
using namespace std;
long long T,n,tn,ans,m,l,r;
string s;
int main()
{
 	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
//	cin>>T;
	T=1;
	while(T--)
	{
		cin>>n;
		m=(n+1)/2;
		cout<<m<<'\n';
		cout.flush();
		l=1;
		r=l+((n+1)/2)-1;
		for (int i=1;i<=m;i++)
		{
			cout<<l<<' '<<r<<'\n';
			cout.flush();
			l++;
			r++;
		}
		cin>>s;
		if(s[0]=='1')
		{
			ans=(n+1)/2;
			for (int i=1;i<s.length();i++)
			{
				if(s[i]=='0')
				{
					ans=i-1;
					break;
				}
			}
		}
		else
		{
			ans=n;
			for (int i=1;i<s.length();i++)
			{
				if(s[i]=='1')
				{
					ans=i+((n+1)/2);
					break;
				}
			}
		}
		cout<<ans<<'\n';
		cout.flush();
	}
	return 0;
}