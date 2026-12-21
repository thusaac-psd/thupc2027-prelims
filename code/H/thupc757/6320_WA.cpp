#include<bits/stdc++.h>
#define ll long long
using namespace std;
int vis[4000010],fa[4000010],cv[4000010];
int a[4000010],ta[4000010],sa[4000010];
vector<int> edg[4000010];
int t,n;
int u,v;
ll ans;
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
		ans+=(ll)(ta[sa[i]]-ta[sa[i-1]])*(cnt+1);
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
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		int tn=n;
		for(int i=1;i<tn;i++){
			scanf("%d%d",&u,&v);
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
		printf("%lld\n",ans);
		ans=0;
		for(int i=1;i<=n;i++) edg[i].clear();
	}
	return 0;
}