#include<bits/stdc++.h>

#define ll long long
#define mk make_pair
#define fi first
#define se second

using namespace std;

#define gc getchar
inline int read(){
	int x=0,f=1;char c=getchar();
	for(;(c<'0'||c>'9');c=getchar()){if(c=='-')f=-1;}
	for(;(c>='0'&&c<='9');c=getchar())x=x*10+(c&15);
	return x*f;
}

const int mod=998244353;
int ksm(int x,ll y,int p=mod){
	int ans=1;y%=(p-1);
	for(int i=y;i;i>>=1,x=1ll*x*x%p)if(i&1)ans=1ll*ans*x%p;
	return ans%p;
}
int inv(int x,int p=mod){return ksm(x,p-2,p)%p;}
mt19937 rnd(time(0));
int randint(int l,int r){
	uniform_int_distribution<>dist(l,r);
	return dist(rnd);
}
void add(int &x,int v){x+=v;if(x>=mod)x-=mod;}
void Mod(int &x){if(x>=mod)x-=mod;}
int cmod(int x){if(x>=mod)x-=mod;return x;}

template<typename T>void cmax(T &x,T v){x=max(x,v);}
template<typename T>void cmin(T &x,T v){x=min(x,v);}

const int N=2e6+5;
vector<int>G[N];
int a[N],n;
ll f[N],g[N],ans;

void dp1(int u,int fa){
	f[u]=g[u]=0;
	for(int v:G[u])if(v!=fa){
		dp1(v,u);int t=a[v]-a[u];
		if(t>=0)cmax(f[u],f[v]+t),cmax(g[u],g[v]);
		else cmax(f[u],f[v]),cmax(g[u],g[v]-t);
	}
	// cout<<"dp1 u = "<<u<<" f,g = "<<f[u]<<" "<<g[u]<<endl;
}
void dp2(int u,int fa){
	// cout<<"dp2 u = "<<u<<" f,g = "<<f[u]<<" "<<g[u]<<" a = "<<a[u]<<endl;
	// cmin(ans,f[u]+g[u]+abs(a[u]+f[u]-g[u]));
	vector<int>sons;
	for(int v:G[u])sons.emplace_back(v);
	
	int k=sons.size();if(k==0)return ;
	vector<ll>pf(k),pg(k),sf(k),sg(k),vf(k),vg(k);
	for(int i=0;i<k;i++){
		int v=sons[i],t=a[v]-a[u];
		if(t>=0)vf[i]=f[v]+t,vg[i]=g[v];
		else vf[i]=f[v],vg[i]=g[v]-t;
	}
	pf[0]=pg[0]=0,sf[k-1]=sg[k-1]=0;
	for(int i=1;i<k;i++){
		pf[i]=max(pf[i-1],vf[i]),pg[i]=max(pg[i-1],vg[i]);
	}
	for(int i=k-2;i>=0;i--){
		sf[i]=max(sf[i+1],vf[i]),sg[i]=max(sg[i+1],vg[i]);
	}
	for(int i=0;i<k;i++){
		int v=sons[i];if(v==fa)continue;
		f[u]=max(pf[i],sf[i]),g[u]=max(pg[i],sg[i]);
		// cout<<" "<<u<<" -> "<<v<<" now f,g = "<<"("<<f[u]<<","<<g[u]<<") ("<<f[v]<<","<<g[v]<<")"<<endl;

		ll fu=f[u],gu=g[u],fv=f[v],gv=g[v],d=min(f[u],f[v])-min(g[u],g[v]),now=0;
		if(fu>=fv)now+=fv,fu-=fv,fv=0;
		else now+=fu,fv-=fu,fu=0;
		if(gu>=gv)now+=gv,gu-=gv,gv=0;
		else now+=gu,gv-=gu,gu=0;
		// cmin(ans,now+abs(a[u]+d+fu-gu)+abs(a[v]+d+fv-gv)+);
		cmin(ans,max({(f[u]+g[u]+f[v]+g[v]+abs(a[u]-a[v]))/2,f[u]+g[v]+max(0,a[v]-a[u]),f[v]+g[u]+max(0,a[u]-a[v])}));
		// cmax()
		
		int t=a[u]-a[v];
		if(t>=0)cmax(f[v],f[u]+t),cmax(g[v],g[u]);
		else cmax(f[v],f[u]),cmax(g[v],g[u]-t);

		dp2(v,u);
	}
}

void solve(){
	n=read();ans=1e18;
	for(int i=1;i<=n;i++)a[i]=read();
	if(n==1){cout<<abs(a[1])<<'\n';return ;}
	for(int i=2;i<=n;i++){
		int u=read(),v=read();
		G[u].emplace_back(v),G[v].emplace_back(u);
	}
	dp1(1,0);
	// puts("ok");
	dp2(1,0);
	cout<<ans<<'\n';

	for(int i=1;i<=n;i++)vector<int>().swap(G[i]),f[i]=g[i]=0;
}


signed main(void){

#ifndef ONLINE_JUDGE
	freopen("in.txt","r",stdin);
#endif

	int tt=read();while(tt--)solve();

	return 0;
}