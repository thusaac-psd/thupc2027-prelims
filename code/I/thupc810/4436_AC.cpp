#include<bits/stdc++.h>
using namespace std;
long long i,t,n,x[4],y[4],u[4],v[4],a,b,c,d,e,f;
bool solve()
{
	cin>>x[1]>>y[1]>>x[2]>>y[2]>>x[3]>>y[3];
	cin>>u[1]>>v[1]>>u[2]>>v[2]>>u[3]>>v[3];
	a=x[2]-x[1];b=x[3]-x[1];c=y[2]-y[1];d=y[3]-y[1];e=u[1]-x[1];f=v[1]-y[1];
	if((e*d-b*f)%(a*d-b*c)!=0)return 0;
	if((a*f-e*c)%(a*d-b*c)!=0)return 0;
	if(((e*d-b*f)-(a*f-e*c))/(a*d-b*c)%3!=0)return 0;
	if(u[2]-u[1]==x[2]-x[1]&&v[2]-v[1]==y[2]-y[1]&&u[3]-u[1]==x[3]-x[1]&&v[3]-v[1]==y[3]-y[1])return 1;
	if(u[2]-u[1]==x[1]-x[3]&&v[2]-v[1]==y[1]-y[3]&&u[3]-u[1]==x[1]-x[2]&&v[3]-v[1]==y[1]-y[2])return 1;
	if(u[2]-u[1]==x[3]-x[2]&&v[2]-v[1]==y[3]-y[2]&&u[3]-u[1]==x[1]-x[2]&&v[3]-v[1]==y[1]-y[2])return 1;
	if(u[2]-u[1]==x[2]-x[1]&&v[2]-v[1]==y[2]-y[1]&&u[3]-u[1]==x[2]-x[3]&&v[3]-v[1]==y[2]-y[3])return 1;
	if(u[2]-u[1]==x[1]-x[3]&&v[2]-v[1]==y[1]-y[3]&&u[3]-u[1]==x[2]-x[3]&&v[3]-v[1]==y[2]-y[3])return 1;
	if(u[2]-u[1]==x[3]-x[2]&&v[2]-v[1]==y[3]-y[2]&&u[3]-u[1]==x[3]-x[1]&&v[3]-v[1]==y[3]-y[1])return 1;
	return 0;
}
int main()
{
	cin>>t;
	while(t--)
	{
		if(solve())cout<<"YES\n";
		else cout<<"NO\n";
	}
	return 0;
}