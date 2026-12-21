#include<bits/stdc++.h>
using namespace std;
int main()
{
	ios_base::sync_with_stdio(false);
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
	{
		cout<<i<<' '<<i+m-1<<endl;
	}
	string s;
	cin>>s;
	int ans=n,mx=0,mn=n;
	for(int i=1;i<=m;i++)
	{
		if(s[i-1]=='1')
		{
			mx=max(mx,i+m-1);
			mn=min(mn,i);
		}
	}
	if(mn<n and mn!=1)ans=mn+m-1;
	else if(mx>0 and mx!=m+m-1)ans=mx-m+1;
	else if(mx>0)ans=m;
	cerr<<mn<<' '<<mx<<endl;
	cout<<ans<<endl;
	
	return 0;
}