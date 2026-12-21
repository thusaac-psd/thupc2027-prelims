#include <bits/stdc++.h>
using namespace std;
int T,n,ee,qi[2000006];
long long v[2000006],as,vl;
long long dp[2000006],dj[2000006];
struct aa{
	int to;
	int nx;
} e[4000006];
void ad(int x,int y){
	ee++;
	e[ee].to=y;
	e[ee].nx=qi[x];
	qi[x]=ee;
}
void dfs(int d,int fa){
	long long mx=0,mxi=0;
	for (int k=qi[d];k;k=e[k].nx){
		if (e[k].to==fa) continue;
		dfs(e[k].to,d);
		dp[d]+=dp[e[k].to];
		mx=max(mx,v[e[k].to]+dj[e[k].to]);
		mxi=max(mxi,dj[e[k].to]);
	}
	if (mx>v[d]){
		dp[d]+=mx-v[d];
		dj[d]=mx-v[d];
	}
	if (mxi>dj[d]){
		dp[d]+=mxi-dj[d];
		dj[d]=mxi;
	}
	if (v[d]+dj[d]>vl){
		dp[d]-=v[d]+dj[d]-vl;
		dj[d]=vl-v[d];
	}
	for (int k=qi[d];k;k=e[k].nx){
		if (e[k].to==fa) continue;
		dp[d]-=min(dj[d],dj[e[k].to]);
	}
	if (d==1){
		as=min(as,dp[d]);
	}
}
void dfs2(int d,int fa,long long fdp,long long fdj){
	long long mx=0,mxi=0,mx2=0,mxi2=0,tdp=0,jt=0;
	for (int k=qi[d];k;k=e[k].nx){
		if (e[k].to==fa) continue;
		if (mx<v[e[k].to]+dj[e[k].to]){
			mx2=mx;
			mx=v[e[k].to]+dj[e[k].to];
		}
		else mx2=max(mx2,v[e[k].to]+dj[e[k].to]);
		if (mxi<dj[e[k].to]){
			mxi2=mxi;
			mxi=dj[e[k].to];
		}
		else mxi2=max(mxi2,dj[e[k].to]);
		tdp+=dp[e[k].to];
		jt+=min(vl-v[d],dj[e[k].to]);
	}
	tdp+=fdp;
	jt+=min(vl-v[d],fdj);
	as=min(as,tdp-jt+min(vl-v[d],max(max(mxi,fdj),max(mx,v[fa]+fdj)-v[d])));
	for (int k=qi[d];k;k=e[k].nx){
		if (e[k].to==fa) continue;
		tdp-=dp[e[k].to];
		jt-=min(vl-v[d],dj[e[k].to]);
		long long mxii=mxi;
		if (dj[e[k].to]==mxii) mxii=mxi2;
		mxii=max(mxii,fdj);
		long long mii=mx;
		if (dj[e[k].to]+v[e[k].to]==mii) mii=mx2;
		mii=max(mii,v[fa]+fdj);
		long long awa=min(vl-v[d],max(mxii,mii-v[d]));
		dfs2(e[k].to,d,tdp-jt+min(vl-v[d],max(mxii,mii-v[d])),awa);
		tdp+=dp[e[k].to];
		jt+=min(vl-v[d],dj[e[k].to]);
	}
}
void ck(long long vls){
	vl=vls;
	as=1e18;
	for (int i=1;i<=n;i++){
		dp[i]=dj[i]=0;
	}
	dfs(1,0);
	dfs2(1,0,0,0);
	as+=vls;
}
int main(){
	cin>>T;
	while(T--){
		scanf("%d",&n);
		long long ax=0;
		for (int i=1;i<=n;i++){
			scanf("%lld",&v[i]);
			qi[i]=0;
			ax=max(ax,v[i]);
		}
		ee=0;
		int v,u;
		for (int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			ad(u,v);
			ad(v,u);
		}
		ck(2);
		long long l=ax,r=1e18;
		while(l+3<=r){
			long long mid=(r-l+1)/3;
			ck(l+mid);
			long long at=as;
			ck(l+mid+mid);
			long long bt=as;
			if (at<=bt){
				r=l+mid+mid;
			}
			else l=l+mid;
		}
		long long ans=1e18;
		for (long long i=l;i<=r;i++){
			ck(i);
			ans=min(ans,as);
		}
		printf("%lld\n",ans);
	}
	return 0; 
} 