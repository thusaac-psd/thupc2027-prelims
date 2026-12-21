#include"bits/stdc++.h"
using namespace std;
int T,m1=0,m2=0;
string a,b,ans;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>a>>b;
		m1=0,m2=0;
		for(int i=0;i<a.size();i++)
		{
			m1^=(1<<(a[i]-'a'));
		}
		for(int i=0;i<b.size();i++)
		{
			m2^=(1<<(b[i]-'a'));
		}
		if(m1==m2)
		{
			ans+='1';
		}
		else
		{
			ans+='0';
		}
	}
	cout<<ans<<'\n';
	return 0;
}