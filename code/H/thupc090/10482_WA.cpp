#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5,inf=1e18;
int T,n,ans,a[N],f[2][N],g[2][N];
vector<int>son[N];
void dfs(int u,int fa){
	f[1][u]=g[1][u]=0;
	int mx=max(0ll,a[u]),nx=0;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		dfs(v,u);
		if(f[0][v]>mx){
			nx=mx;
			mx=f[0][v];
		}
		else if(f[0][v]>nx){
			nx=f[0][v];
		}
	}
	f[0][u]=nx;
	mx=max(0ll,-a[u]),nx=0;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		if(g[0][v]>mx){
			nx=mx;
			mx=g[0][v];
		}
		else if(g[0][v]>nx){
			nx=g[0][v];
		}
	}
	g[0][u]=nx;
	int sum1=0,sum2=0;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		ans-=min(f[0][u],f[0][v])+min(g[0][u],g[0][v]);
		sum1+=max(0ll,f[0][v]-f[0][u]);
		sum2+=max(0ll,g[0][v]-g[0][u]);
	}
	mx=0,nx=0;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		if(f[1][v]>mx){
			nx=mx;
			mx=f[1][v];
		}
		else if(f[1][v]>nx){
			nx=f[1][v];
		}
	}
	f[0][u]+=nx;
	g[0][u]+=nx;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		ans-=min(nx,f[1][v]);
		f[1][u]+=max(0ll,f[1][v]-nx);
	}
	mx=0,nx=0;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		if(g[1][v]>mx){
			nx=mx;
			mx=g[1][v];
		}
		else if(f[1][v]>nx){
			nx=g[1][v];
		}
	}
	g[0][u]+=nx;
	f[0][u]+=nx;
	for(auto v:son[u]){
		if(v==fa){
			continue;
		}
		ans-=min(nx,g[1][v]);
		g[1][u]+=max(0ll,g[1][v]-nx);
	}
	ans+=f[0][u]+g[0][u];//cout<<u<<" "<<ans<<" "<<f[0][u]<<" "<<f[1][u]<<" "<<g[0][u]<<" "<<g[1][u]<<"\n";
	if(a[u]>=0){
		if(f[0][u]>=a[u]+g[0][u]){
			int k=max(0ll,f[0][u]-a[u]-g[0][u]-sum2);
			ans+=k;
			sum2=max(0ll,sum2-k);
			f[1][u]+=min(g[1][u],k);
			g[1][u]=max(0ll,g[1][u]-k);
			g[0][u]=f[0][u]-a[u];
		}
		else{
			int k=max(0ll,a[u]+g[0][u]-f[0][u]-sum1);
			ans+=k;
			sum1=max(0ll,sum1-k);
			g[1][u]+=min(f[1][u],k);
			f[1][u]=max(0ll,f[1][u]-k);
			f[0][u]=a[u]+g[0][u];
		}
	}
	else{
		a[u]=-a[u];
		if(g[0][u]>=a[u]){
			int k=max(0ll,g[0][u]-a[u]-f[0][u]-sum1);
			ans+=k;
			sum1=max(0ll,sum1-k);
			g[1][u]+=min(f[1][u],k);
			f[1][u]=max(0ll,f[1][u]-k);
			f[0][u]=g[0][u]-a[u];
		}
		else{
			int k=max(0ll,a[u]+f[0][u]-g[0][u]-sum2);
			ans+=k;
			sum2=max(0ll,sum2-k);
			f[1][u]+=min(g[1][u],k);
			g[1][u]=max(0ll,g[1][u]-k);
			g[0][u]=a[u]+f[0][u];
		}
	}
	f[1][u]+=sum1;
	g[1][u]+=sum2;
}
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			son[i].clear(); 
		} 
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			son[x].push_back(y);
			son[y].push_back(x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
/*
1
10
2 2 1 3 2 1 3 2 1 3
1 2
2 3
3 4
1 5
5 6
6 7
1 8
8 9
9 10
*/