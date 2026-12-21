#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2000000;
int T,n,u,v,fa[N+5],a[N+5],h[N+5],to[N*2+5],nxt[N*2+5],et;
void adde(int u,int v){
	to[++et]=v;
	nxt[et]=h[u];
	h[u]=et;
}
ll tmx[N+5],tmn[N+5];
ll pmx[N+5],pmn[N+5];
ll fmx,smx,fmn,smn;
void clr(){
	for(int i=1;i<=n;i++){
		tmx[i]=tmn[i]=0;
		pmx[i]=pmn[i]=0;
		h[i]=0;
	}
	et=0;
}
void dfs1(int x,int f){
	fa[x]=f;
	for(int i=h[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		dfs1(to[i],x);
		tmx[x]=max(tmx[x],tmx[to[i]]);
		tmn[x]=min(tmn[x],tmn[to[i]]);
	}
	if(f){
		tmx[x]+=max(0,a[f]-a[x]);
		tmn[x]+=min(0,a[f]-a[x]);
	}
}
void dfs2(int x,int f){
	fmx=smx=fmn=smn=0;
	for(int i=h[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		if(tmx[to[i]]>fmx) smx=fmx,fmx=tmx[to[i]];
		else if(tmx[to[i]]>smx) smx=tmx[to[i]];
		if(tmn[to[i]]<fmn) smn=fmn,fmn=tmn[to[i]];
		else if(tmn[to[i]]<smn) smn=tmn[to[i]];
	}
	for(int i=h[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		if(tmx[to[i]]==fmx) pmx[to[i]]=max(pmx[x],smx);
		else pmx[to[i]]=max(pmx[x],fmx);
		if(tmn[to[i]]==fmn) pmn[to[i]]=min(pmn[x],smn);
		else pmn[to[i]]=min(pmn[x],fmn);
		pmx[to[i]]+=max(0,a[to[i]]-a[x]);
		pmn[to[i]]+=min(0,a[to[i]]-a[x]);
	}
	for(int i=h[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		dfs2(to[i],x);
	}
}
ll ans,cmx,cmn,cur;
ll Lmx,Lmn,Rmx,Rmn;
void dfs3(int x,int f){ 
	for(int i=h[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		dfs3(to[i],x);
		Lmx=pmx[to[i]]-max(0,a[to[i]]-a[x]);
		Lmn=pmn[to[i]]-min(0,a[to[i]]-a[x]);
		Rmx=tmx[to[i]];
		Rmn=tmn[to[i]];
		cmx=max(Lmx,Rmx);
		cmn=min(Lmn,Rmn);
		if(a[x]>=a[to[i]]){
			cur=cmx-cmn;
			if(cmx+cmn>a[x]) cur+=cmx+cmn-a[x];
			if(cmx+Lmn<a[x]) cur+=a[x]-cmx-Lmn;
			if(cmn+Rmx>a[to[i]]) cur+=cmn+Rmx-a[to[i]];
			if(cmn+cmx<a[to[i]]) cur+=a[to[i]]-cmn-cmx;
			ans=min(ans,cur); 
		}
		if(a[x]<=a[to[i]]){
			cur=cmx-cmn;
			if(cmn+cmx<a[x]) cur+=a[x]-cmn-cmx;
			if(cmn+Lmx>a[x]) cur+=cmn+Lmx-a[x];
			if(cmx+Rmn<a[to[i]]) cur+=a[to[i]]-cmx-Rmn;
			if(cmx+cmn>a[to[i]]) cur+=cmx+cmn-a[to[i]];
			ans=min(ans,cur); 
		}
		
	}
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		adde(u,v),adde(v,u);
	}
	dfs1(1,0);
	dfs2(1,0);
	ans=LLONG_MAX;
	for(int i=1;i<=n;i++){
		cmx=cmn=0;
		for(int j=h[i];j;j=nxt[j]){
			if(fa[i]==to[j]) continue;
			cmx=max(cmx,tmx[to[j]]);
			cmn=min(cmn,tmn[to[j]]);
		}
		cmx=max(cmx,pmx[i]);
		cmn=min(cmn,pmn[i]);
		ans=min(ans,cmx-cmn+abs(cmx+cmn-a[i]));
	}
	dfs3(1,0);
	printf("%lld\n",ans);
	clr();
}
int main(){
	scanf("%d",&T);
	while(T--) solve();
	return 0;
} 