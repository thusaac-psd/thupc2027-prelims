#include<bits/stdc++.h>
using namespace std;
long long t,i,j,n,s,x,u[500005],v[500005],w[500005],z;
map<long long,vector<long long> >a;
long long get(long long x,long long k)
{
	long long b[4]={0};
	for(long long i=1;i<=k;i=i+1)
	{
		if(a[x].size())
		{
			b[i]=a[x].back();
			a[x].pop_back();
		}
		else
		{
			if(x%3)return 0;
			b[i]=get(x/3,3);
			if(b[i]==0)return 0;
		}
	}
	if(k>1)
	{
		z=z+1;
		u[z]=b[1];v[z]=b[2];w[z]=b[3];
	}
	if(k==1)return b[1];
	if(k==2)return min(b[1],b[2]);
	return min(b[1],min(b[2],b[3]));
}
bool solve()
{
	cin>>n;s=0;z=0;a.clear();
	for(i=1;i<=n;i=i+1)
	{
		cin>>x;s=s+x;
		a[x].push_back(i);
	}
	for(i=s/(s&-s);i<s;i=i*2)
	for(j=i;;j=j/3)
	{
		while(a[j].size())
		{
			x=get(j,2);
			if(x==0)return 0;
			a[j*2].push_back(x);
		}
		if(j%3!=0)break;
	}
	return get(s,1);
}
int main()
{
	cin>>t;
	while(t--)
	{
		if(solve())
		{
			cout<<"YES\n"<<z<<"\n";
			for(i=1;i<=z;i=i+1)
			{
				if(w[i]==0)cout<<"2 "<<u[i]<<" "<<v[i]<<"\n";
				else cout<<"3 "<<u[i]<<" "<<v[i]<<" "<<w[i]<<"\n";
			}
		}
		else cout<<"NO\n";
	}
	return 0;
}