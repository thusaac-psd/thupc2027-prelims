#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c1[2000010],c2[2000010],ans[2000010];
int vis[4000010],fa[4000010],cv[4000010];
long long a[4000010],ta[4000010],sa[4000010];
vector<int> edg[4000010];
int t,n;
int u,v;
ll ans2;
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
		ans[x]+=rk11-rk12+rk21-rk22-tmp;
	}
	else{
		c2[x]+=a[x];
		ll tmp=min(a[x],rk21-rk22);
		ans[x]+=rk11-rk12+rk21-rk22-tmp;
	}
}
int gf(int x){
	if(fa[x]==x) return x;
	return fa[x]=gf(fa[x]);
}
void sol(){
	for(int i=1;i<=n;i++) sa[i]=i;
	sort(sa+1,sa+n+1,[&](int x,int y){return ta[x]<ta[y];});
	for(int i=1;i<=n;i++){
		vis[i]=1;
		fa[i]=i;
		cv[i]=0;
	}
	int cnt=0;
	for(int i=1;i<=n;i++){
		ans2+=(ll)(ta[sa[i]]-ta[sa[i-1]])*(cnt+1);
		vis[sa[i]]=0;
		cv[sa[i]]=0;
		for(int j:edg[sa[i]]){
			if(vis[j]==1) cv[sa[i]]++;
			else{
				int tmp=gf(j);
				if(cv[tmp]>1) cnt--;
				fa[tmp]=sa[i];
				cv[sa[i]]+=cv[tmp]-1;
			}
		}
		if(cv[sa[i]]>1) cnt++;
	}
}
int aa[4000010],xx[4000010],yy[4000010];
int main(){
//	freopen("a.txt","r",stdin);
//	freopen("b.txt","w",stdout);
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			xx[i]=u,yy[i]=v;
			edg[u].push_back(v);
			edg[v].push_back(u);
		}
		dfs(1,0);
		long long res=ans[1]+c1[1]+c2[1];
//		printf("%lld\n",ans[1]+c1[1]+c2[1]);
		for(int i=1;i<=n;i++) edg[i].clear();
		int tn=n;
		for(int i=1;i<tn;i++){
			u=xx[i],v=yy[i];
//			scanf("%d%d",&u,&v);
			if((a[u]<0&&a[v]>0)||(a[u]>0&&a[v]<0)){
				n++;
				a[n]=0;
				edg[u].push_back(n);
				edg[n].push_back(u);
				edg[v].push_back(n);
				edg[n].push_back(v);
			}
			else{
				edg[u].push_back(v);
				edg[v].push_back(u);
			}
		}
		for(int i=1;i<=n;i++){
			if(a[i]<0) ta[i]=-a[i];
			else ta[i]=a[i];
		}
		sol();
		printf("%lld\n",min(ans2,res));
		ans2=0;
		for(int i=1;i<=n;i++) edg[i].clear();
	}
	return 0;
}