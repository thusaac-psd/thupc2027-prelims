#include<bits/stdc++.h>
#define ______ namespace
#define _______ std
using ______ _______;
int read()
{
	int s=0,w=1;
	char ch=getchar();
	while(ch<'0'||ch>'9') w=ch=='-'?-1:1,ch=getchar();
	while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
	return s*w;
}
using ll=long long;
const int mxn=2e6+5;
int a[mxn];
ll dp[mxn][3][3];
/*
min:-1,0,1
max:-1,0,1
*/
vector<int> t[mxn];
inline void ckmax(ll &x,ll y)
{
	x=max(x,y);
}
void dfs(int d,int fa)
{
	memset(dp[d],-127/3,sizeof(dp[d]));
	int i,j,k,l;
	dp[d][0][0]=-a[d];
	dp[d][1][1]=0;
	dp[d][2][2]=a[d];
	for(auto x:t[d])
		if(x!=fa)
		{
			dfs(x,d);
			ll tp[3][3];
			memset(tp,-127/3,sizeof(tp));
			for(i=-1;i<=1;i++)
				for(j=-1;j<=1;j++)
					if(dp[d][i+1][j+1]>-1e16)
						for(k=(i==-1?0:-1);k<=1;k++)
							for(l=-1;l<=min(1,1-j);l++)
								ckmax(tp[i+min(k,0)+1][j+max(l,0)+1],dp[d][i+1][j+1]+dp[x][k+1][l+1]);
			memcpy(dp[d],tp,sizeof(tp));
		}
//	cout<<d<<'#'<<endl;
//	for(i=0;i<3;i++,cout<<endl)
//		for(j=0;j<3;j++)
//			cout<<dp[d][i][j]<<' ';
			
//	min=-1
//	max=0
//	
//	min=0
//	max=1
}
int main()
{
	int T=read();
	while(T--)
	{
		int n=read(),i,j;
		for(i=1;i<=n;i++)
			a[i]=read();
		for(i=1;i<=n;i++)
			t[i].clear();
		for(i=1;i<n;i++)
		{
			int x=read(),y=read();
			t[x].push_back(y);
			t[y].push_back(x);
		}
		dfs(1,0);
		ll ans=-1e18;
		for(i=0;i<3;i++)
			for(j=0;j<3;j++)
				ans=max(ans,dp[1][i][j]);
		printf("%lld\n",ans);
	}
} 
/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4


1
3
2 -1 2
1 2
2 3
*/