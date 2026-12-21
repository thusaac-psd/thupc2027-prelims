#include<bits/stdc++.h>
using namespace std;
int ans[200005][2];
int main()
{
	int n,l,r;
	char c;
	cin>>n;
	l=1;
	r=n;
	if(n==2)
	{
		ans[1][0]=ans[1][1]=1;
	}
	else if(n==3)
	{
		ans[1][0]=ans[1][1]=1;
		ans[2][0]=ans[2][1]=2;
	}
	else if(n==4)
	{
		ans[1][0]=1;
		ans[2][0]=ans[1][1]=2;
		ans[2][1]=3;
	}
	else
	{
		ans[1][0]=1;
		ans[1][1]=2;
		for(int i=2;i+3<=n;i+=2)
		{
			ans[i/2+1][0]=i;
			ans[i/2+1][1]=i+2;
		}
		ans[(n+1)/2][0]=n-2+(n&1);
		ans[(n+1)/2][1]=n-1;
	}
	cout<<(n+1)/2<<'\n';
	cout.flush();
	for(int i=1;i<=(n+1)/2;i++)
	{
		cout<<ans[i][0]<<' '<<ans[i][1]<<'\n';
		cout.flush();
	}
	for(int i=1;i<=(n+1)/2;i++)
	{
		cin>>c;
		if(c=='0')
		{
			if(ans[i][0]<=r and ans[i][1]>=r)
			{
				r=min(r,ans[i][0]-1);
			}
			if(ans[i][0]<=l and ans[i][1]>=l)
			{
				l=max(l,ans[i][1]+1);
			}
		}
		else
		{
			l=max(l,ans[i][0]);
			r=min(r,ans[i][1]);
		}
	}
	cout<<l;
	cout.flush();
	return 0;
}