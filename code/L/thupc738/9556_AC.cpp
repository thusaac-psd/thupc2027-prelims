#include<bits/stdc++.h>
#define int long long
#define MP make_pair
#define GP pair<int,int> 
#define MT make_tuple
#define GT tuple<int,int,int>
#define CKE if(CHECK)
#define FRE if(FIL)
using namespace std;
const int CHECK=0,FIL=0;int read();
const int N=2005,mod=1000000007;
int n,w,pw,rt,a[N],fa[N],dep[N],p[N],fl[N],f[N],inv[N],res;
vector<int> v[N];
void dfs(int t){
	p[dep[t]]=t;
	for(auto i:v[t]){
		if(fa[t]==i) continue;
		fa[i]=t,dep[i]=dep[t]+1;dfs(i);
	}
	if(pw>0 && a[t]*N+t>a[rt]*N+rt && dep[t]>=pw
		&& a[t]-a[rt]==dep[t]-pw*2){
	  	fl[p[dep[t]-pw+1]]++;
	}f[t]=1;
	for(auto i:v[t]){if(fa[t]!=i) f[t]=f[t]*(fl[i]+1)%mod;}
}
void solve1(int t,int nw){
	if(t!=rt && a[t]-a[rt]==dep[t]){
		res=(res+nw)%mod;nw=nw*2%mod;}
	for(auto i:v[t]){
		if(fa[t]!=i) solve1(i,nw);}
}
void solve(int t,int nw){
//if(f[t]>1)cout<<t<<' '<<nw<<' '<<f[t]<<'\n';
	res=(res+nw*(f[t]-1))%mod;
	for(auto i:v[t]){
		if(fa[t]==i) continue;
		int pnw=nw;
		if(dep[t]>=pw) pnw=pnw*(f[t]*inv[fl[i]+1]%mod)%mod;
		solve(i,pnw);
	}
}
void solve2(int t){
	if(a[t]*N+t>a[rt]*N+rt && a[t]-a[rt]==dep[t]+w) res=(res+1)%mod; 
	for(auto i:v[t]){
		if(fa[t]==i) continue;
		solve2(i);
	}
}
signed main(){
	//ios::sync_with_stdio(false);
	//cin.tie(0);cout.tie(0);
	FRE freopen(".in","r",stdin);
	FRE freopen(".out","w",stdout);
	int T=read();while(T--){
		n=read();w=read();
		if(w<=0 && !((-w)&1)) pw=-w/2;
		else pw=-1;
		inv[0]=inv[1]=1;
		for(int i=2;i<=n;i++)
			inv[i]=inv[i-(mod%i)]*(mod/i+1)%mod;
		for(int i=1;i<=n;i++){
			v[i].clear();
		}
		for(int i=1;i<n;i++){
			int x=read();int y=read();
			v[x].emplace_back(y);
			v[y].emplace_back(x);
		}
		for(int i=1;i<=n;i++) a[i]=read();
		res=n;
		for(rt=1;rt<=n;rt++){
			for(int i=1;i<=n;i++){
				fa[i]=dep[i]=fl[i]=f[i]=0;
			}dfs(rt);
		//	cout<<"solve "<<rt<<'\n';
			if(pw>0){solve(rt,1);}
			else if(pw<0) solve2(rt); 
			else solve1(rt,1);
		}
		printf("%lld\n",res);
	}
	return 0;
}
int read(){
	int Ca=0;char Cr=' ';int Cf=1;
	while(Cr<'0' || Cr>'9'){Cr=getchar();if(Cr=='-'){Cf=-1;}}
	while(Cr>='0' && Cr<='9'){Ca=Ca*10+Cr-48;Cr=getchar();}
	return Ca*Cf;
}