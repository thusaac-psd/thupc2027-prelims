#include <bits/stdc++.h>
using namespace std;
using llt=long long;
llt x[5],y[5],u[5],v[5];
bool solve()
{
	llt c=x[1]-u[1];
	for(int i=1;i<=3;i++)
	{
		if(x[i]-u[i]!=c) return 0;
	}
	llt p=abs(x[2]-x[1]),q=abs(x[3]-x[1]);
	if(c%(__gcd(p,q))!=0) return 0;
	llt d=y[1]-v[1];
	for(int i=1;i<=3;i++)
	{
		if(y[i]-v[i]!=d) return 0;
	}
	llt a=abs(y[2]-y[1]),b=abs(y[3]-y[1]);
	if(d%(__gcd(a,b))!=0) return 0;
	c=abs(c);
	d=abs(d);
	if((c*b-d*q)%(p*b-q*a)!=0) return 0;
	if((c*a-d*p)%(q*a-p*b)!=0) return 0;
	llt A=(c*b-d*q)/(p*b-q*a);
	llt B=(c*a-d*p)/(q*a-p*b);
//	cout<<A<<" "<<B<<"\n";
	if((A-B)%3!=0) return 0;
	return 1;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		for(int i=1;i<=3;i++) cin>>x[i]>>y[i];
		for(int i=1;i<=3;i++) cin>>u[i]>>v[i];
		int fl=solve();
		x[1]=x[2]+x[3]-x[1];
		y[1]=y[2]+y[3]-y[1];
		fl|=solve();
		if(fl) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}
/*
1
0 0 2 0 0 2
2 2 4 2 2 4
*/