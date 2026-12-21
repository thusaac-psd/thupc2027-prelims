#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n;
int q1[N],q2[N],cnt,a[N],now;
char c;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	//cout<<(n+1)/2<<"\n";
	if(n==2)
	{
		cout<<1<<"\n"<<"1 1"<<"\n";
		cout.flush();
		cin>>a[1];
		if(a[1]==1)	cout<<1;
		else	cout<<2;
		return 0;
	}
	++cnt;
	q1[cnt]=1;
	q2[cnt]=2;
	for(now=2;now<n-2;now+=2)
	{
		q1[++cnt]=now;
		q2[cnt]=now+2;
	}
	++cnt;
	q1[cnt]=now;
	q2[cnt]=now+1;
	cout<<cnt<<"\n";
	for(int i=1;i<=cnt;++i)
	{
		cout<<q1[i]<<" "<<q2[i]<<"\n";
	}
	cout.flush();
	for(int i=1;i<=cnt;++i)
	{
		cin>>c;
		a[i]=c-'0';
	}
		
	for(int i=1;i<cnt;++i)
	{
		if(a[i]&&a[i+1])
		{
			cout<<q2[i];
			return 0;
		}
	}
	for(int i=1;i<=cnt;++i)
	{
		if(a[i])
		{
			if(i==1)cout<<1;
			else	cout<<(q1[i]+q2[i]+1)/2;
			return 0;
		}
	}
	cout<<n;
	cout.flush();
	return 0;
	
}