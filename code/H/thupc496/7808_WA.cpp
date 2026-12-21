#include<iostream>
#include<vector>
#include<set>
using namespace std;
#define maxn 200'0005
#define int long long
struct edge{
	int to,next;
}e[maxn<<1];
int n,a[maxn],b[maxn],c1[maxn],c2[maxn],d1[maxn],d2[maxn],h[maxn],tot,ans;
void addedge(int u,int v){
	e[++tot].to=v;
	e[tot].next=h[u];
	h[u]=tot;
	return;
}
void dfs1(int x,int fa){
	b[x]=a[x]-a[fa];
	for(int i=h[x];i;i=e[i].next){
		if(e[i].to==fa){
			continue;
		}
		dfs1(e[i].to,x);
	}
	return;
}
void dfs2(int x,int fa){
	c1[x]=d1[x]=c2[x]=d2[x]=0;
	int maxc1=0,idc,maxc2=0,maxd1=0,idd,maxd2=0;
	for(int i=h[x];i;i=e[i].next){
		if(e[i].to==fa){
			continue;
		}
		dfs2(e[i].to,x);
		if(c1[e[i].to]+c2[e[i].to]>maxc1){
			maxc2=maxc1;
			maxc1=c1[e[i].to]+c2[e[i].to];
			idc=e[i].to;
		}
		else{
			maxc2=max(maxc2,c1[e[i].to]+c2[e[i].to]);
		}
		if(d1[e[i].to]+d2[e[i].to]>maxd1){
			maxd2=maxd1;
			maxd1=d1[e[i].to]+d2[e[i].to];
			idd=e[i].to;
		}
		else{
			maxd2=max(maxd2,d1[e[i].to]+d2[e[i].to]);
		}
	}
	if(maxc1){
		c1[x]=min(c1[idc],maxc1-maxc2);
		c2[x]=maxc1-c1[x];
	}
	if(maxd1){
		d1[x]=min(d1[idd],maxd1-maxd2);
		d2[x]=maxd1-d1[x];
	}
	if(b[x]>0){
		int tmp=min(b[x],d2[x]);
		ans+=tmp;
		b[x]-=tmp;
		d2[x]-=tmp;
		tmp=min(b[x],d1[x]);
		ans+=tmp;
		b[x]-=tmp;
		d1[x]-=tmp;
		c1[x]+=b[x];
	}
	else{
		b[x]=-b[x];
		int tmp=min(b[x],c2[x]);
		ans+=tmp;
		b[x]-=tmp;
		c2[x]-=tmp;
		tmp=min(b[x],c1[x]);
		ans+=tmp;
		b[x]-=tmp;
		c1[x]-=tmp;
		d1[x]+=b[x];
	}
	return;
}
signed main(){
	int t;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			addedge(u,v);
			addedge(v,u);
		}
		dfs1(1,0);
		dfs2(1,0);
		cout<<ans+c1[1]+d1[1]+(c2[1]+d2[1]?2:0)<<'\n';
		tot=ans=0;
		for(int i=1;i<=n;i++){
			h[i]=0;
		}
	}
	return 0;
}