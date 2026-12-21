#include<bits/stdc++.h>
#define N 2000005
#define ll long long
using namespace std;
int T;
int n;
vector<int> g[N];
ll a[N];
ll ans=0;
ll zv[N],fv[N];
ll zz[N],ff[N];
void dfs(int x,int f){
	for(auto i:g[x]){
		if(i==f) continue;
		dfs(i,x);
	}
	if(g[x].size()==1&&f){
		if(a[x]<0) zv[x]=-a[x],fv[x]=0;
		else fv[x]=a[x],zv[x]=0;
		return ;
	}
	int cnt=0;
	for(auto i:g[x]){
		if(i==f) continue;
		++cnt;
		zz[cnt]=zv[i],ff[cnt]=fv[i];
	}
	sort(zz+1,zz+cnt+1);
	sort(ff+1,ff+cnt+1);
	ll vz=zz[cnt-1],vf=ff[cnt-1];
	if(vz-vf+a[x]>0){
		vf+=vz-vf+a[x];
	}
	else{
		vz+=-(vz-vf+a[x]);
	}
	if(vf<=ff[cnt] and vz<=zz[cnt]){
		ll z=min(ff[cnt]-vf,zz[cnt]-vz);
		vf+=z,vz+=z;
	}
	fv[x]=vf,zv[x]=vz;
	ans+=max(0ll,max(ff[cnt]-vf,zz[cnt]-vz));
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		cout<<ans+fv[1]+zv[1]<<'\n';
		for(int i=1;i<=n;i++) g[i].clear();
	}
	return 0;
}