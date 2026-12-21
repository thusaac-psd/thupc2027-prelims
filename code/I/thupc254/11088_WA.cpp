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

vct<vct<int>>p={{},{0},{1},{2},{0,1},{1,0}};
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
	int operator*(const node&o)
	{
		return x*o.y-y*o.x;
	}
	bool operator==(const node&o)
	{
		return x==o.x&&y==o.y;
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
	node t1={2*a[0].x-a[1].x-a[2].x,2*a[0].y-a[1].y-a[2].y};
	node t2={2*a[1].x-a[0].x-a[2].x,2*a[1].y-a[0].y-a[2].y};
	int d=t1*t2;
	for(auto vec:p)
	{
		node tmp[3]={a[0],a[1],a[2]};
		for(int i:vec)
		{
			tmp[i]={tmp[(i+1)%3].x+tmp[(i+2)%3].x-tmp[i].x,tmp[(i+1)%3].y+tmp[(i+2)%3].y-tmp[i].y};
		}
		node t=b[0]-tmp[0];
		if(t==b[1]-tmp[1]&&t==b[2]-tmp[2]&&t*t1%d==0&&t*t2%d==0)
		{
			cout<<"YES\n";
			return;
		}
	}
	cout<<"NO\n";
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