#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c1[2000010],c2[2000010],ans[2000010];
vector<int> edg[2000010];
ll a[2000010];
int t,n;
int u,v;
void dfs(int x,int y){
	ll rk11=0,rk12=0,rk21=0,rk22=0;
	ans[x]=0;
	for(int i:edg[x]){
		if(i==y) continue;
		dfs(i,x);
		if(c1[i]>rk11){
			rk12=rk11;
			rk11=c1[i];
		}
		else rk12=max(rk12,c1[i]);
		if(c2[i]>rk21){
			rk22=rk21;
			rk21=c2[i];
		}
		else rk22=max(rk22,c2[i]);
		ans[x]+=ans[i];
	}
	c1[x]=rk12;
	c2[x]=rk22;
	a[x]=a[x]+rk12-rk22;
	if(a[x]<0){
		c1[x]+=-a[x];
		ll tmp=min(-a[x],rk11-rk12);
		rk12+=tmp;
	}
	else{
		c2[x]+=a[x];
		ll tmp=min(a[x],rk21-rk22);
		rk22+=tmp;
	}
	ll tmp=min(rk11-rk12,rk21-rk22);
	c1[x]+=tmp;
	c2[x]+=tmp;
	rk12+=tmp;
	rk22+=tmp;
	ans[x]+=rk11-rk12+rk21-rk22;
}
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			edg[u].push_back(v);
			edg[v].push_back(u);
		}
		dfs(1,0);
		printf("%lld\n",ans[1]+c1[1]+c2[1]);
		for(int i=1;i<=n;i++) edg[i].clear();
	}
	return 0;
}