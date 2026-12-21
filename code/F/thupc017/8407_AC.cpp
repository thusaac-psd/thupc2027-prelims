#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("Ofast")
using namespace std;
int n;
int a[200005];
int get(int x)
{
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return x;
}
int get2(int x)
{
	int c=0;
	while(x%2==0) x/=2,c++;
	return c;
}
int get3(int x)
{
	int c=0;
	while(x%3==0) x/=3,c++;
	return c;
}
struct node
{
	int x,y,z;
};
vector<int> t[65][65];
int num[65];
void test()
{
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	int sum=0;
	for(int i=1;i<=n;i++)
		sum+=a[i];
	for(int i=2;i<=n;i++)
		if(get(a[i])!=get(a[i-1]))
		{
			cout<<"No\n";
			return;
		}
	if(get(a[1])!=get(sum))
	{
		cout<<"No\n";
		return;
	}
	for(int i=1;i<=n;i++)
		if(sum%a[i])
		{
			cout<<"No\n";
			return;
		}
	for(int i=1;i<=n;i++)
		a[i]/=get(a[i]);
	sum/=get(sum);
	int tx=get2(sum),ty=get3(sum);
	for(int i=0;i<=tx;i++)
		for(int j=0;j<=ty;j++)
			t[i][j].clear();
	vector<node> v;
	for(int i=1;i<=n;i++)
		t[get2(a[i])][get3(a[i])].push_back(i);
	for(int i=0;i<tx;i++)
	{
		for(int j=0;j<=ty;j++)
			num[j]=t[i][j].size();
		num[ty+1]=0;
		for(int j=0;j<=ty;j++)
			if(num[j]&1)
				num[j+1]++,num[j]-=3;
		if(num[ty+1])
		{
			cout<<"No\n";
			return;
		}
		for(int j=ty;j;j--)
			if(num[j]<0)
			{
				if(num[j]<-n)
				{
					cout<<"No\n";
					return;
				}
				num[j-1]+=num[j]*3;
				num[j]=0;
			}
		if(num[0]<0)
		{
			cout<<"No\n";
			return;
		}
		for(int j=0;j<=ty;j++)
			while(t[i][j].size()>num[j])
			{
				int x=t[i][j].back();t[i][j].pop_back();
				int y=t[i][j].back();t[i][j].pop_back();
				int z=t[i][j].back();t[i][j].pop_back();
				t[i][j+1].push_back(min({x,y,z}));
				v.push_back({x,y,z});
			}
		for(int j=0;j<=ty;j++)
			while(t[i][j].size())
			{
				int x=t[i][j].back();t[i][j].pop_back();
				int y=t[i][j].back();t[i][j].pop_back();
				t[i+1][j].push_back(min(x,y));
				v.push_back({x,y,0});
			}
	}
	for(int i=0;i<ty;i++)
		while(!t[tx][i].empty())
		{
			int x=t[tx][i].back();t[tx][i].pop_back();
			int y=t[tx][i].back();t[tx][i].pop_back();
			int z=t[tx][i].back();t[tx][i].pop_back();
			t[tx][i+1].push_back(min({x,y,z}));
			v.push_back({x,y,z});		
		}
	cout<<"Yes\n"<<v.size()<<"\n";
	for(node x:v)
	{
		if(x.z)
			cout<<"3 "<<x.x<<" "<<x.y<<" "<<x.z<<"\n";
		else
			cout<<"2 "<<x.x<<" "<<x.y<<"\n";
	}
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	for(int i=1;i<=t;i++)
		test();
}