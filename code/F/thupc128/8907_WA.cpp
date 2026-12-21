#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e6+9;
int n,T;
vector<int> vc[50][64];
struct Node
{
	int x,y,z;
};
vector<Node>ans;
bool find(int i,int j)
{
	// cerr<<i<<' '<<j<<endl;
	if(j==0)
	return false;
	while(vc[i][j-1].size()<2)
	{
		bool fd=find(i,j-1);
		// cerr<<"????"<<endl;
		if(fd==0)
		return false;
	}
	if(vc[i][j-1].size()>=2)
	{
		int x=vc[i][j-1].back();
		vc[i][j-1].pop_back();
		int y=vc[i][j-1].back();
		vc[i][j-1].pop_back();
		Node now={x,y,0};
		ans.push_back(now);
		vc[i][j].push_back(min(x,y));
		// cout<<"!"<<i<<' '<<j-1<<'\n';
		return true;
	}
	return true;
}
int mx=0,nd=0,sum=0;
void solve()
{
	cin>>n;
	int p=0,sum=0;
	mx=nd=0;
	bool fl=0;
	for(int x=0;x<50;x++)
	for(int y=0;y<64;y++)
	{
		vc[x][y].clear();
	}
	for(int i=1;i<=n;i++)
	{
		int num;
		cin>>num;
		sum+=num;
		int x=0,y=0;
		while(num%2==0)
		{
			y++;
			num/=2;
		}
		while(num%3==0)
		{
			x++;
			num/=3;
		}
		if(num!=1)
		{
			if(p==0)
			p=num;
			if(p!=num)
			fl=1;
		}
		vc[x][y].push_back(i);
	}
	while(sum%3==0)
	{
		sum/=3;
		mx++;
	}
	while(sum%2==0)
	{
		sum/=2;
		nd++;
	}
	if(fl==1)
	{
		cout<<"No\n";
		return;
	}
	ans.clear();
	for(int i=0;i<mx;i++)
	{
		for(int j=63;j>=0;j--)
		{
			while(vc[i][j].size()%3)
			{
				bool fd=find(i,j);
				if(fd==0)
				{
					fl=1;
					break;
				}
			}
			if(fl==1)
			break;
			while(vc[i][j].size()>=3)
			{
				int x=vc[i][j].back();
				vc[i][j].pop_back();
				int y=vc[i][j].back();
				vc[i][j].pop_back();
				int z=vc[i][j].back();
				vc[i][j].pop_back();
				Node now={x,y,z};
				ans.push_back(now);
				vc[i+1][j].push_back(min(x,min(y,z)));
				// cout<<i<<' '<<j<<'\n';
			}
		}
		if(fl)
		break;
	}
	if(fl)
	{
		cout<<"No\n";
		return;
	}
	bool fd=0;
	if(vc[mx][nd].size()||find(mx,nd))
	fd=1;
	if(fd)
	{
		cout<<"Yes\n";
		cout<<ans.size()<<'\n';
		for(auto u:ans)
		{
			if(u.z==0)
			{
				cout<<2<<' '<<u.x<<' '<<u.y<<'\n';
			}
			else
			{
				cout<<3<<' '<<u.x<<' '<<u.y<<' '<<u.z<<'\n';
			}
		}
	}
	else
	{
		cout<<"No\n";
		return;
	}
}
signed main()
{
	// ios::sync_with_stdio(0);
	// cin.tie(0);
	// cout.tie(0);
	cin>>T;
	while(T--)
	solve();
	return 0;
}
/*
2 3 3 4 



*/