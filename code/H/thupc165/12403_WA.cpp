#include<bits/stdc++.h>
#define int long long
using namespace std;

int T,n,a[2000005],b[2000005],f[2000005][2],g[2000005][2],ans;
vector<int>mp[2000005];

void dfs(int x,int fa){
	b[x]=a[x]-(x==fa?0:a[fa]);
	for(auto y:mp[x])if(y!=fa){
		dfs(y,x);
		f[x][0]=max(f[x][0],f[y][0]);
		f[x][1]=max(f[x][1],f[y][1]);
	}
	if(x!=1){
		if(b[x]>0)f[x][0]+=b[x];
		else f[x][1]-=b[x];
	}
}

void dfsEX(int x,int fa){
	int rf[2]={0,0};
	for(auto y:mp[x]){
		if(y==fa){
			rf[0]=max(rf[0],g[x][0]);
			rf[1]=max(rf[1],g[x][1]);
		}
		else{
			rf[0]=max(rf[0],f[y][0]);
			rf[1]=max(rf[1],f[y][1]);
		}
	}
	ans=min(ans,rf[0]+rf[1]+abs(rf[1]-rf[0]-a[x]));
	if(x!=1){
		int f0=f[x][0]-max(0ll,a[x]-a[fa]),f1=f[x][1]-max(0ll,a[fa]-a[x]);
		int g0=g[x][0]-max(0ll,a[fa]-a[x]),g1=g[x][1]-max(0ll,a[x]-a[fa]);
		int xx=a[x]+f1-f0,yy=a[fa]+g1-g0;
		if(g1>f1){
			if(xx<0)xx=max(0ll,xx-g1+f1);
		}
		else{
			if(yy<0)yy=max(0ll,yy-f1+g1);
		}
		if(g0>f0){
			if(xx>0)xx=min(0ll,xx+g0-f0);
		}
		else{
			if(yy>0)yy=min(0ll,yy+f0-g0);
		}
		ans=min(ans,max(f0,g0)+max(f1,g1)+abs(xx)+abs(yy));
	}
	int mxm[2]={x==1?0:g[x][0],x==1?0:g[x][1]};
	for(auto y:mp[x])if(y!=fa){
		g[y][0]=mxm[0];g[y][1]=mxm[1];
		mxm[0]=max(mxm[0],f[y][0]);
		mxm[1]=max(mxm[1],f[y][1]);
	}
	mxm[0]=mxm[1]=0;
	reverse(mp[x].begin(),mp[x].end());
	for(auto y:mp[x])if(y!=fa){
		g[y][0]=max(g[y][0],mxm[0])+max(0ll,a[x]-a[y]);
		g[y][1]=max(g[y][1],mxm[1])+max(0ll,a[y]-a[x]);
		mxm[0]=max(mxm[0],f[y][0]);
		mxm[1]=max(mxm[1],f[y][1]);
	}
	for(auto y:mp[x])if(y!=fa)dfsEX(y,x);
}

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n;ans=1000000000000000000ll;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			mp[x].push_back(y);mp[y].push_back(x);
		}
		dfs(1,1);
		dfsEX(1,1);
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			mp[i].clear();
			f[i][0]=f[i][1]=g[i][0]=g[i][1]=0;
		}
	}
	return 0;
}
