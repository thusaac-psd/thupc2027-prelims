#include<bits/stdc++.h>

using namespace std;

using ll=long long;
const int N=2e6+9;

int fa[N],n;
vector<int> e[N];
array<ll,2> Fp[N],Fn[N];
ll a[N],fp[N],fn[N],gp[N],gn[N];
inline void Upd(array<ll,2> &x,ll k){for(int i=0;i<2;i++) if(k>x[i]) swap(k,x[i]);}
inline ll Get(array<ll,2> x,ll k){return k==x[0]?x[1]:x[0];}

inline void Adjust(ll a,ll &p,ll &q){
	ll dlt=a+p-q;
	if(dlt<0) p-=dlt;
	if(dlt>0) q+=dlt;
}
inline void DFS1(int x){
	fp[x]=fn[x]=0,Fp[x]=Fn[x]={0,0};
	for(int y:e[x]){
		if(y==fa[x]) continue ;
		fa[y]=x;
		DFS1(y);
		Upd(Fp[x],fp[y]);
		Upd(Fn[x],fn[y]);
	}
	fp[x]=Fp[x][0],fn[x]=Fn[x][0];
	Adjust(a[x],fp[x],fn[x]);
}
inline void DFS2(int x){
	if(fa[x]){
		gp[x]=max(Get(Fp[fa[x]],fp[x]),gp[fa[x]]);
		gn[x]=max(Get(Fn[fa[x]],fn[x]),gn[fa[x]]);
		Adjust(a[fa[x]],gp[x],gn[x]);
	}else gp[x]=gn[x]=0;
	for(int y:e[x]) if(y!=fa[x]) DFS2(y);
}

inline void Solve(){
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}

	ll ans=LLONG_MAX;
	DFS1(1),DFS2(1);
	for(int x=1;x<=n;x++){
		ll ip=max(Fp[x][0],gp[x]),in=max(Fn[x][0],gn[x]);
		Adjust(a[x],ip,in);
		ans=min(ans,ip+in);
		ans=min(ans,max(fp[x],gp[x])+max(fn[x],gn[x]));
		// cout<<x<<" : "<<fp[x]<<' '<<fn[x]<<" | "<<gp[x]<<' '<<gn[x]<<" | "<<Fp[x][0]<<' '<<Fp[x][1]<<' '<<Fn[x][0]<<' '<<Fn[x][1]<<endl;
	}

	cout<<ans<<endl;

	for(int i=1;i<=n;i++) e[i].clear();
}

signed main(){
	int T;
	cin>>T;
	while(T--) Solve();

	return 0;
}