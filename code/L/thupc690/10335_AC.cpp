//#include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
using namespace std;
constexpr const int N=2e3,P=1e9+7;
int n,k,h,s,a[N+1],depth[N+1],cnt[N+1],f[N+1];
pair<int,int>value[N+1];
vector<int>g[N+1];
void dfs(int x,int fx){
	static vector<int>p;
	depth[x]=depth[fx]+1;
	p.push_back(x);
	cnt[x]=0;
	bool flag=value[s]<value[x] && a[x]-a[s]==depth[x]+k;
	if(h>0&&flag){
		cnt[p[depth[x]-h+1]]++;
	}
	int f0=0,f1=0;
	for(int v:g[x]){
		if(v==fx){
			continue;
		}
		dfs(v,x);
		f1=(f1*(cnt[v]+1ll)+(f0+1ll)*f[v])%P;
		f0=(f0*(cnt[v]+1ll)+cnt[v])%P;
	}
	f[x]=(f0+f1)%P;
	if(flag){
		if(h==0){
			f[x]=(2ll*f[x]+1)%P;
		}else if(h<0){
			f[x]=(f[x]+1)%P;
		}
	}
	p.pop_back();
}
int main(){
	/*freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);*/
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int T;
	cin>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			g[i].resize(0);
		}
		depth[0]=-1;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			cin>>a[i];
			value[i]={a[i],i};
		}
		h=-1;
		if(k<=0&&k%2==0){
			h=-k/2;
		}
		int ans=0;
		for(s=1;s<=n;s++){
			dfs(s,0);
			ans=(ans+f[s]+1)%P;
		}
		cout<<ans<<'\n';
	}
	
	cout.flush();
	
	/*fclose(stdin);
	fclose(stdout);*/
	return 0;
}