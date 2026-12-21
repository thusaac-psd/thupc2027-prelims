#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=2e6+10,mod=998244353;
int t;
int n,m,p,q;
int a[N],b[N];
int fact[N+10],ni[N+10];
char s[N];
int c[N];

signed main()
{
	cin>>n;
	if(n%2==0)
	{
		m=n/2;
		for(int i=1;i<=m;i++)
		{
			a[i]=1+i,b[i]=n/2+i;
		}
	}
	else
	{
		m=(n+1)/2;
		for(int i=1;i<=m;i++)
		{
			a[i]=i,b[i]=n/2+i;
		}
	}
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
	{
		cout<<a[i]<<" "<<b[i]<<endl;
	}
	scanf("%s",s+1);
	for(int i=1;i<=m;i++)
	{
		c[i]=s[i]-'0';
		c[i]+=c[i-1];
	}
	int ans=1;
	int l=1,r=1;
	for(int i=2;i<=n;i++)
	{
		while(l<=m && b[l]<i) l++;
		while(r<m && a[r+1]<=i) r++;
//		cerr<<i<<"  "<<l<<" "<<r<<"\n";
		if(c[r]-c[l-1]==r-l+1 && c[r]-c[l-1]==c[m])
		{
			ans=i;
			break;
		}
	}
	cout<<ans<<endl;
}