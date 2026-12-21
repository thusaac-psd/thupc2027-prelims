#include<bits/stdc++.h>
using namespace std;
const long long N=2000005;
long long T,n,m,l,r,z,h[N],t[N<<1],nx[N<<1],p[N],q[N],a[N],x[N],y[N];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--)
	{
		m=0;
		l=1;
		r=1;
		z=0;
		cin>>n;
		for(long long i=1;i<=n;i++)cin>>a[i],h[i]=0,p[i]=0;
		for(long long i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			t[++m]=v;
			nx[m]=h[u];
			h[u]=m;
			t[++m]=u;
			nx[m]=h[v];
			h[v]=m;
			p[u]++;
			p[v]++;
		 } 
		 for(long long i=1;i<=n;i++)
		 {
		 	if(p[i]<=1)r=i;
		 	p[i]=-1;
		 }
		 p[r]=0;
		 q[1]=r;
		 z=llabs(a[r]);
		 for(long long i=1;i<=l;i++)
		 {
		 	long long v=q[i];
		 	for(long long j=h[v];j;j=nx[j])
		 	{
		 		long long c=t[j];
		 		if(p[c]==-1)
		 		{
		 			p[c]=v;
		 			q[++l]=c;
				 }
			 }
		 }
		 for(long long i=n;i>=1;i--)
		 {
		 	long long v=q[i];
		 	x[v]=y[v]=0;
		 	for(long long j=h[v];j;j=nx[j])
		 	{
		 		long long c=t[j];
		 		if(c==p[v])continue;
		 		long long u=max(a[c],0ll)-max(a[v],0ll);
		 		long long w=max(-a[c],0ll)-max(-a[v],0ll);
		 		if(u<w)swap(u,w);
		 		u=max(0ll,u+x[c]);
		 		w=max(0ll,w+y[c]);
		 		if(v==r)z+=u+w;
		 		if(u>x[v])
		 		{
		 			y[v]=x[v];
		 			x[v]=u;
				 }
				 else if(u>y[v])
				 {
				 	y[v]=u;
				 }
				 if(w>y[v])y[v]=w;
			 }
		  } 
		  cout<<z<<endl;
	}
 } 