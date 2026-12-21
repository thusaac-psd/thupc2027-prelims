#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,top,d[N];
pair<int,int> e[N];
int main()
{
	cin>>n;
	if(n==2) e[1]={1,1};
	else if(n%2==0)
	{
		int m=n/2;
		e[++top]={2,3};
		for(int i=2;i<=m-1;i++) e[++top]={2*i-1,2*i+1};
		e[++top]={n-1,n+1};
	}
	else 
	{
		int m=(n-1)/2;
		if(m==1) e[++top]={1,1},e[++top]={2,2};	
		else 
		{
			e[++top]={2,3};	
			for(int i=2;i<=m-1;i++) e[++top]={2*i-1,2*i+1};
			e[++top]={2*m-1,2*m},e[++top]={n,n}; 
		}
	}
	cout<<top<<"\n";
	cout.flush();
	for(int i=1;i<=top;i++) 
	{
		cout<<e[i].first<<' '<<e[i].second<<"\n";
		cout.flush();
	}
	string s;
	cin>>s;
	s=" "+s;
	for(int i=1;i<=top;i++)
	{
		int l=e[i].first,r=e[i].second;
		if(s[i]=='1') d[l]++,d[r+1]--;
		else
		{
			if(l>1) d[1]++,d[l]--;
			if(r<n) d[r+1]++,d[n+1]--;
		}
	}
	for(int i=1;i<=n;i++) d[i]+=d[i-1];
	for(int i=1;i<=n;i++)
	{
		if(d[i]==top) 
		{
			cout<<i<<"\n";
			cout.flush();
			return 0;
		}
	}
	return 0;
}
