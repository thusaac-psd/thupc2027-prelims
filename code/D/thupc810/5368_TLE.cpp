#include<bits/stdc++.h>
using namespace std;
long long i,j,t,n,m,p[4000004],s,q[4000004],a,b;
int main()
{
	cin>>t;
	while(t--)
	{
		cin>>n;s=0;
		for(i=1;i<=n;i=i+1)
		{
			cin>>p[i];
			s=s+(p[i]==i);
		}
		b=s;
		for(m=2;m<=n;m=m*2)
		{
			for(i=0;i<m;i=i+1)q[i]=q[i/2]/2+i%2*m/2;
			for(i=1;i+m-1<=n;i=i+1)
			{
				a=s;
				for(j=0;j<m;j=j+1)
				a=a-(p[i+j]==i+j)+(p[i+q[j]]==i+j);
				b=max(b,a);
			}
		}
		cout<<b<<"\n";
	}
	return 0;
}