#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=2e5+5;
int n,m;
int a[N];

vector<int> id[65][45];
int ans[N][4];	//i hebing faqibianhao

int take(int x,int y)
{
	if(id[x][y].size()>0)
	{
		int u=id[x][y].back();
		id[x][y].pop_back();
		return u;
	}

	if(y==0)
		return 0;
	
	int b[4];

	for(int i=1;i<=3;i++)
	{
		b[i]=take(x,y-1);
		if(b[i]==0)
			return 0;
	}

	m++;
	ans[m][0]=3;
	ans[m][1]=b[1];
	ans[m][2]=b[2];
	ans[m][3]=b[3];

	return min({b[1],b[2],b[3]});
}

bool solve()
{
	cin>>n;
	int sum=0;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		sum+=a[i];
	}

	int A=0,B=0;
	while(sum%2==0)
	{
		sum/=2;
		A++;
	}
	while(sum%3==0)
	{
		sum/=3;
		B++;
	}

	m=0;
	for(int x=0;x<=A;x++)
	{
		for(int y=0;y<=B;y++)
		{
			id[x][y].clear();
		}
	}

	for(int i=1;i<=n;i++)
	{
		int t=a[i];
		int x=0,y=0;

		while(t%2==0)
		{
			t/=2;
			x++;
		}
		while(t%3==0)
		{
			t/=3;
			y++;
		}

		if(t!=sum||x>A||y>B)
			return false;
		id[x][y].push_back(i);
	}

	for(int x=0;x<A;x++)
	{
		for(int y=B;y>=0;y--)
		{
			while(id[x][y].size()>0)
			{
				int u=take(x,y);
				int v=take(x,y);
				if(v==0)
					return false;

				m++;
				ans[m][0]=2;
				ans[m][1]=u;
				ans[m][2]=v;
				id[x+1][y].push_back(min(u,v));
			}
		}
	}

	if(take(A,B)==0)
		return false;
	
	return true;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	cin>>T;
	while(T--)
	{
		if(!solve())
		{
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		cout<<m<<"\n";

		for(int i=1;i<=m;i++)
		{
			cout<<ans[i][0]<<" ";
			for(int j=1;j<=ans[i][0];j++)
			{
				cout<<ans[i][j]<<" ";
			}
			cout<<"\n";
		}
	}



	return 0;
}