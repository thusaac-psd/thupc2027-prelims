#include<iostream>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int N;
int T;
int a[2000008];
int f[2000008],up[2][2000008];
vector<int> ed[2000008];
vector<int> id[2];
bool cmp0(int x,int y)
{
	return up[0][x]<up[0][y];
}
bool cmp1(int x,int y)
{
	return up[1][x]<up[1][y];
}
void solve(int u,int fa)
{
	int k=0,num=0,num0=0;
	for(auto v:ed[u])
	{
		if(v==fa) continue;
		solve(v,u);
		num0+=f[v];
	}
	id[0].clear();id[1].clear();
	for(auto v:ed[u])
	{
		if(v==fa) continue;
		id[0].push_back(v);
		id[1].push_back(v);
	}
	id[0].push_back(0);
	id[1].push_back(0);
	sort(id[0].begin(),id[0].end(),cmp0);
	sort(id[1].begin(),id[1].end(),cmp1);
	
	f[u]=num0+abs(a[u]);
	int k0=-a[u];
	if(a[u]>0) up[1][u]=a[u],up[0][u]=0;
	else up[0][u]=-a[u],up[1][u]=0;
	
	//	cout<<" u:"<<u<<" "<<f[u]<<" "<<up[0][u]<<" "<<up[1][u]<<"--\n";
	for(int i=0;i<(int)id[0].size();i++)
	{
		k=0;num=num0;
		for(int j=1;j<=1;j++)//////
		{
			int v=id[j][i];
			num=num-((int)id[j].size()-i)*(up[j][v]-(-k));
			k=up[j][v]*(j==0?1:-1);
			//			cout<<"  after "<<v<<":"<<num<<" "<<k<<" "<<(num+k*(j==0?1:-1)+abs(a[u]+k))<<"\n";
			if(num+k*(j==0?1:-1)+abs(a[u]+k)<=f[u])
			{
				//				cout<<"**:"<<num<<" "<<k*(j==0?1:-1)<<" "<<abs(a[u]+k)<<"\n";
				if(num+k*(j==0?1:-1)+abs(a[u]+k)<f[u]) up[j][u]=k*(j==0?1:-1);
				else up[j][u]=max(up[j][u],k*(j==0?1:-1));
				f[u]=num+k*(j==0?1:-1)+abs(a[u]+k);
			}
			if((a[i]>0)==j)
			{
				if((i==(int)id[j].size()-1||up[j][id[j][i+1]]>k0)&&k0>up[j][v])
				{
					if(num-((int)id[j].size()-i-1)*(k0-up[j][v])+k0<=f[u])
					{
						//						cout<<"upd__"<<j<<" \n";
						if(num-((int)id[j].size()-i-1)*(k0-up[j][v])+k0<f[u]) up[j][u]=k0;
						else up[j][u]=max(up[j][u],k0);
						f[u]=num-((int)id[j].size()-i-1)*(k0-up[j][v])+k0;
					}
				}
			}
		}
	}
	
	//	cout<<u<<":"<<f[u]<<" "<<up[0][u]<<" "<<up[1][u]<<"\n";
}
signed main()
{
	cin>>T;
	while(T--)
	{
		cin>>N;
		for(int i=1;i<=N;i++) cin>>a[i];
		for(int i=1;i<N;i++)
		{
			int u,v;
			cin>>u>>v;
			ed[u].push_back(v);
			ed[v].push_back(u);
		}
		solve(1,0);
		cout<<f[1]<<"\n";
		for(int i=1;i<=N;i++)
		{
			f[i]=up[0][i]=up[1][i]=0;
			ed[i].clear();
		}
	}
	return 0;
}
/*
1
4
2 0 2 1
1 2
2 3
2 4


1
1
-3
ans:3

1
3
2 -1 2
1 2
2 3
ans:5

1
4
0 1 1 1
1 2
1 3
1 4
ans:2

1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
ans:5

1
2
-2 3
1 2

1
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4

1
4
0 0 0 0
1 2
1 3
1 4

*/