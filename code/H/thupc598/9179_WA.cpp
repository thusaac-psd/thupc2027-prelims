#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,n,e,nex[1000005],beg[1000005],to[1000005],a[1000005],dp[1000005],z0[1000005],f0[1000005],r[1000005],rr[1000005];
void add(int x,int y){
	to[++e]=y;
	nex[e]=beg[x];
	beg[x]=e;
}
void dfs(int x,int fa){
	if(a[x]>0)f0[x]=a[x],z0[x]=0;
	else z0[x]=-a[x],f0[x]=0;
	r[x]=rr[x]=-1;
	for(int i=beg[x];i;i=nex[i])
		if(to[i]!=fa){
			dfs(to[i],x);
			r[x]=max(r[x],min(z0[to[i]]+r[to[i]]-z0[x],f0[to[i]]+r[to[i]]-f0[x]));
			if(r[x]>rr[x])swap(rr[x],r[x]);
			r[x]=max(r[x],max(z0[to[i]]+rr[to[i]]-z0[x],f0[to[i]]+rr[to[i]]-f0[x]));
			if(r[x]>rr[x])swap(rr[x],r[x]);
		}
	if(r[x]==-1)r[x]=0;
	if(rr[x]==-1)rr[x]=0;
	int zx=z0[x]+r[x],fx=f0[x]+r[x];
	dp[x]=zx+fx;
	for(int i=beg[x];i;i=nex[i])
		if(to[i]!=fa){
			int whiteqwq=max(r[x],min(min(rr[x],zx-z0[to[i]]),fx-f0[to[i]])); 
			dp[x]+=dp[to[i]]+whiteqwq-r[to[i]]-min(zx,z0[to[i]]+whiteqwq)-min(fx,f0[to[i]]+whiteqwq);
		}
}
signed main(){
	scanf("%lld",&T);
	while(T--){
		scanf("%lld",&n);
		e=0;
		for(int i=1;i<=n;i++)
			scanf("%lld",&a[i]),dp[i]=beg[i]=z0[i]=f0[i]=r[i]=rr[i]=0;
		int x,y;
		for(int i=1;i<n;i++)
			scanf("%lld%lld",&x,&y),add(x,y),add(y,x);
		dfs(1,0);
		printf("%lld\n",dp[1]);
	}
	return 0;
}