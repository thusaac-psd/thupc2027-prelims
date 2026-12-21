#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,l,r,s,tmp,tmp2;
char ans[100010],a[100010];
void solve(int i,char x)
{
	if(a[i]==x)
	{
		return;
	}
	tmp+=(a[i]==ans[i])-(x==ans[i]);
	a[i]=x;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0); 
	cin>>n;
	if(n==1)
	{
		cout<<1<<endl;
		fflush(stdout);
		return 0;
	}
	m=(n+1)/2;
	for(int i=1;i<=m;i++)
	{
		l=min(n,i+1);
		r=min(n,m+i);
		cout<<l<<" "<<r<<"\n";
		fflush(stdout);
	}
	cin>>(ans+1);
	tmp=1;
	for(int i=1;i<=n;i++)
	{
		for(int j=tmp;j<max(1ll,i-m)&&j<=tmp2;j++)
		{
			solve(j,'0');
		}
		for(int j=max(tmp,min(m,i-1)+1);j<=tmp2;j++)
		{
			solve(j,'0');
		}
		for(int j=max(max(1ll,i-m),tmp2+1);j<=min(m,i-1);j++)
		{
			solve(j,'1');
		}
		if(max(1ll,i-m)>tmp2)
		{
			for(int j=max(1ll,i-m);j<=min(min(m,i-1),tmp-1);j++)
			{
				solve(j,'1');
			}
		}
		if(!s)
		{
			cout<<i<<"\n";
			fflush(stdout);
			return 0;
		}
		tmp=max(1ll,i-m);
		tmp2=min(m,i-1);
	}
	return 0;
} 