#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,n,e,nex[1000005],beg[1000005],to[1000005],a[1000005],dp[1000005],z[1000005],f[1000005];
void add(int x,int y){
	to[++e]=y;
	nex[e]=beg[x];
	beg[x]=e;
}
void dfs(int x,int fa){
	int qwq=0;
	for(int i=beg[x];i;i=nex[i])
		if(to[i]!=fa){
			dfs(to[i],x);
			dp[x]+=dp[to[i]];
		}
	z[x]=f[x]=-1;
	int zz=-1,ff=-1;
	for(int i=beg[x];i;i=nex[i])
		if(to[i]!=fa){
			z[x]=max(z[x],z[to[i]]);
			f[x]=max(f[x],f[to[i]]);
			if(z[x]>zz)swap(z[x],zz);
			if(f[x]>ff)swap(f[x],ff);
		}
	//cout<<"qaq:"<<z[x]<<" "<<f[x]<<endl;
	if(z[x]==-1)z[x]=0;
	if(f[x]==-1)f[x]=0;
	if(z[x]-f[x]+a[x]>0)f[x]+=z[x]-f[x]+a[x];
	else z[x]-=z[x]-f[x]+a[x];
	dp[x]+=z[x]+f[x];
	for(int i=beg[x];i;i=nex[i])
		if(to[i]!=fa){
			dp[x]-=min(z[x],z[to[i]]);
			dp[x]-=min(f[x],f[to[i]]);
		}
	//cout<<x<<" "<<dp[x]<<" "<<z[x]<<" "<<f[x]<<endl;
}
signed main(){
	scanf("%lld",&T);
	while(T--){
		scanf("%lld",&n);
		e=0;
		for(int i=1;i<=n;i++)
			scanf("%lld",&a[i]),dp[i]=beg[i]=z[i]=f[i]=0;
		int x,y;
		for(int i=1;i<n;i++)
			scanf("%lld%lld",&x,&y),add(x,y),add(y,x);
		dfs(1,0);
		printf("%lld\n",dp[1]);
	}
	return 0;
}