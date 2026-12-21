#include<bits/stdc++.h>
using namespace std;
int T,n,a[2000005],b[2000005];
long long dp[2000005][3];
vector<int>G[2000005];
void dfs(int x,int fa){
	for(int w:G[x])	if(w!=fa)	dfs(w,x);
	long long f[3][3];
	for(int i=0;i<3;i++)	f[i][0]=f[i][1]=f[i][2]=-1e18;
	f[0][0]=0;
	for(int w:G[x]){
		if(w==fa)	continue;
		long long g[3][3];
		for(int i=0;i<3;i++)	g[i][0]=g[i][1]=g[i][2]=-1e18;
		for(int i=0;i<3;i++)
			for(int j=0;j<3;j++){
				if(f[i][j]==-1e18)	continue;
				if(j+1<3){
					long long c=f[i][j]+dp[w][0];
					g[i][j+1]=max(g[i][j+1],c);
				}
				long long c=f[i][j]+dp[w][1];
				g[i][j]=max(g[i][j],c);
				if(i+1<3){
					long long c=f[i][j]+dp[w][2];
					g[i+1][j]=max(g[i+1][j],c);
				}
			}
		for(int i=0;i<3;i++)
			for(int j=0;j<3;j++)	f[i][j]=g[i][j];
	}
	for(int i=0;i<3;i++)	dp[x][i]=-1e18;
//	int sv[]={-1,0,1};
	for(int i=0;i<3;i++){
		for(int y=-1;y<=1;y++)
			for(int p=0;p<3;p++)
			for(int q=0;q<3;q++){
				if(f[p][q]==-1e18)	continue;
				if(p<=1-y&&q<=1+y&&y+p-q==i-1){
					dp[x][i]=max(dp[x][i],f[p][q]+a[x]*y);
				}
			}
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)	G[i].clear(),cin>>a[i],b[i]=-a[i];
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cout<<max({dp[1][0],dp[1][1],dp[1][2]})<<'\n';
	}
    return 0;
}