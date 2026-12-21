#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1000000007;
vector<int> s[2009];
int n,k;
int a[2009];
int dis[2009][2009];
int as(int x){
	return (x<0?-x:x);
}
void nfs(int t,int fa,int rt){
	if(t==rt){
		dis[t][rt]=0;
	}else{
		dis[t][rt]=dis[fa][rt]+1;
	}
	for(auto v:s[t]){
		if(v!=fa){
			nfs(v,t,rt);
		}
	}
}
int ans;
int f1[2009];//x最小 
int f2[2009];//x最大 
int f3[2009];
vector<int> sz[2009];
void dfs1(int t,int fa){
	sz[t].clear();
	f1[t]=f2[t]=0;
	for(auto v:s[t]){
		if(v==fa){
			continue;
		}
		dfs1(v,t);
		for(auto x:sz[t]){
			for(auto y:sz[v]){ 
				if(as(a[x]-a[y])==dis[x][y]){
					if(a[x]>a[y]){
						ans+=f1[x]*f2[y];
						ans%=mod;
						if(a[x]>a[t]&&a[t]>a[y]&&as(a[x]-a[t])==dis[x][t]&&as(a[t]-a[y])==dis[t][y]){
							ans+=f1[x]*f2[y];
							ans%=mod;
						}
					}else{
						ans+=f1[y]*f2[x];
						ans%=mod;
						if(a[x]<a[t]&&a[t]<a[y]&&as(a[x]-a[t])==dis[x][t]&&as(a[t]-a[y])==dis[t][y]){
							ans+=f1[y]*f2[x];
							ans%=mod;
						}
					}
				}
			}
		}
		for(auto x:sz[v]){
			sz[t].push_back(x);
		}
		sz[v].clear();
	}
	for(auto v:sz[t]){
		if(dis[t][v]+k==as(a[t]-a[v]))
		if(a[v]<a[t]){
			f2[t]+=f2[v];
			f2[t]%=mod;
		}else{
			f1[t]+=f1[v];
			f1[t]%=mod;
		}
	}
	sz[t].push_back(t);
	ans+=f1[t]+f2[t]+1;
	ans%=mod;
	f1[t]++,f2[t]++;
	f1[t]%=mod,f2[t]%=mod;
}
void dfs(int t,int fa,int dep,int rt){//a[t]<a[rt],a[t]>a[rt]
	f1[t]=f2[t]=0;
	f3[t]=0;
	int dp[3][4]={};
	dp[0][0]=1;
	for(auto v:s[t]){
		if(v==fa){
			continue;
		}
		dfs(v,t,dep+1,rt);
		if(dep==k){
			int f[3][4]={};
			for(int i=0;i<3;i++){
				for(int j=0;j<4;j++){
					f[i][j]+=dp[i][j];
					f[min(i+1,2ll)][j]+=f3[v]*dp[i][j];
					if(!((j>>0)&1)){
						f[min(i+1,2ll)][j+1]+=dp[i][j]*f1[v];
					}
					if(!((j>>1)&1)){
						f[min(i+1,2ll)][j+2]+=dp[i][j]*f2[v];
					}
				}
			}
			for(int i=0;i<3;i++)for(int j=0;j<4;j++)dp[i][j]=f[i][j]%mod;
		}
		f1[t]+=f1[v];
		f1[t]%=mod;
		f2[t]+=f2[v];
		f2[t]%=mod;
		f3[t]+=f3[v];
		f3[t]%=mod;
	}
	if(dep==k){
		ans+=dp[2][0]+dp[2][1]+dp[2][2]+dp[2][3];
		ans%=mod;
	}
	if(as(a[t]-a[rt])==dis[t][rt]-2*k){
		if(a[t]<a[rt]){
			f1[t]++;
			f1[t]%=mod;
		}else if(a[t]>a[rt]){
			f2[t]++;
			f2[t]%=mod;
		}else{
			if(t>rt){
				f3[t]++;
				f3[t]%=mod;
			}
		}
	}
}
void _main(){
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		s[i].clear();
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		s[u].push_back(v),s[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=n;i++){
		nfs(i,0,i);
	}
	ans=0;
	if(k==0){
		dfs1(1,0);
		cout<<ans%mod<<endl;
		return;
	}
	ans=n;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(as(a[i]-a[j])==dis[i][j]+k){
				ans++;
			}
		}
	}
	ans%=mod;
	if(k>0){
		cout<<ans<<endl;
		return;
	}
	if(k%2){
		cout<<ans<<endl;
		return;
	}
	k*=-1;
	k/=2;
	for(int i=1;i<=n;i++){
		dfs(i,0,0,i);
	}
	ans%=mod;
	cout<<ans<<endl;
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		_main();
	}
	return 0;
}