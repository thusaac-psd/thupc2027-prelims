#include<bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#define debug(x) cerr<<#x<<" = "<<(x)<<"\n";
#else
#define debug(x)
#endif
#define ll long long
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define vct vector
#define pb push_back
#define int long long

#ifdef LOCAL
bool ____st;
#endif

struct node
{
	int x,y;
	node operator+(const node&o)
	{
		return{x+o.x,y+o.y};
	}
	node operator-(const node&o)
	{
		return{x-o.x,y-o.y};
	}
}a[3],b[3];

void solve()
{
	for(int i=0;i<3;i++)
	{
		cin>>a[i].x>>a[i].y;
	}
	for(int i=0;i<3;i++)
	{
		cin>>b[i].x>>b[i].y;
	}
	#define dis(a,b) (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)
	for(int i=0;i<3;i++)
	{
		if(dis(a[i],a[(i+1)%3])!=dis(b[i],b[(i+1)%3]))
		{
			cout<<"NO\n";
			return;
		}
	}
	for(int mod=2;mod<=3;mod++)
	{
		bool flgg=0;
		for(int x=0;x<mod;x++)
		{
			for(int y=0;y<mod;y++)
			{
				for(int z=0;z<mod;z++)
				{
					node tmp[3]={a[0],a[1],a[2]};
					for(int k=1;k<=x;k++)
					{
						node sum=a[0]+a[1]+a[2];
						tmp[0]={sum.x-2*tmp[0].x,sum.y-2*tmp[0].y};
					}
					for(int k=1;k<=y;k++)
					{
						node sum=a[0]+a[1]+a[2];
						tmp[1]={sum.x-2*tmp[1].x,sum.y-2*tmp[1].y};
					}
					for(int k=1;k<=z;k++)
					{
						node sum=a[0]+a[1]+a[2];
						tmp[2]={sum.x-2*tmp[2].x,sum.y-2*tmp[2].y};
					}
					bool flg=0;
					for(int i=0;i<3;i++)
					{
						if((tmp[i].x%mod+mod)%mod!=(b[i].x%mod+mod)%mod||(tmp[i].y%mod+mod)%mod!=(b[i].y%mod+mod)%mod)
						{
							flg=1;
						}
					}
					if(!flg)
					{
						flgg=1;
					}
				}
			}
		}
		if(!flgg)
		{
			cout<<"NO\n";
			return;
		}
	}
	cout<<"YES\n";
}

/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
Yes
Yes
No
Yes
No
Yes
No

*/

#ifdef LOCAL
bool ____ed;
#endif

signed main()
{
	// freopen(".in","r",stdin);
	// freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
#ifdef LOCAL
	cerr<<(double(&____ed-&____st)/1024/1024)<<"Mib\n";
	double ____ST=clock();
#endif
	int T=1;
	cin>>T;
	while(T--)
	{
		solve();
	}
#ifdef LOCAL
	double ____ED=clock();
	cerr<<'\n'<<(____ED-____ST)/CLOCKS_PER_SEC*1000<<"ms\n";
#endif
	return 0;
}