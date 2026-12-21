#include <bits/stdc++.h>
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
#define endl '\n'
typedef long long ll;
#define fi first
#define se second
#define PII pair<int,int>
#define me(s,x) memset(s,x,sizeof s)
#define pb emplace_back

#define LOCAL
template<typename T>ostream&operator<<(ostream&os,const vector<T>&v)
{
	os<<"[";
	for(int i=0;i<v.size();++i){os<<v[i];if(i!=v.size()-1)os<<", ";}
	os<<"]";
	return os;
}
template<typename T>ostream&operator<<(ostream&os,const set<T>&s){
	os<<"{";bool first=1;
	for(const auto&x:s){if(!first)os<<", ";os<<x;first=0;}
	os<<"}";
	return os;
}
template<typename K,typename V>ostream&operator<<(ostream&os,const map<K,V>&m){
	os<<"{";bool first=1;
	for(const auto&p:m){if(!first)os<<", ";os<<p.fi<<":"<<p.se;first=0;}
	os<<"}";
	return os;
}
template<typename A,typename B>ostream&operator<<(ostream&os,const pair<A,B>&p){
	return os<<"("<<p.fi<<", "<<p.se<<")";
}
#ifdef LOCAL
#define debug(...) cerr<<"["<<#__VA_ARGS__<<"]:",debug_out(__VA_ARGS__)
void debug_out(){cerr<<endl;}
template<typename Head,typename... Tail>
void debug_out(Head H,Tail... T){
	cerr<<" "<<H;
	debug_out(T...);
}
#else
#define debug(...) 42
#endif

template<typename T=int>T read(){T x;cin>>x;return x;}
const int mod=1e9+7;
struct mint{
	int x;mint(int x=0):x(x<0?x+mod:x<mod?x:x-mod){}
	mint(ll y){y%=mod,x=y<0?y+mod:y;}
	mint& operator += (const mint &y){x=x+y.x<mod?x+y.x:x+y.x-mod;return *this;}
	mint& operator -= (const mint &y){x=x<y.x?x-y.x+mod:x-y.x;return *this;}
	mint& operator *= (const mint &y){x=1ll*x*y.x%mod;return *this;}
	friend mint operator + (mint x,const mint &y){return x+=y;}
	friend mint operator - (mint x,const mint &y){return x-=y;}
	friend mint operator * (mint x,const mint &y){return x*=y;}
};mint Pow(mint x,ll y=mod-2){mint z(1);for(;y;y>>=1,x*=x)if(y&1)z*=x;return z;}
const int N=2e3+5;
int a[N];
vector<int> e[N];
int n,k;
int f[N][25];
int dep[N];
mint f1[N];
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	For(i,1,__lg(dep[u])) f[u][i]=f[f[u][i-1]][i-1];
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	foR(i,19,0) if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y) return x;
	foR(i,19,0) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int rta=0;
mint dfs1(int u,int fa,int d){
	mint sum=0;
	for(auto v:e[u]){
		if(v==fa) continue;
		sum+=dfs1(v,u,d+1);
	}
	if(rta+a[u]==d){
		return 1+sum*2;
	}
	else return 1;
}
vector<int> s[N];
mint dfs2(int u,int fa,int d){

}
void MAIN(){
	cin>>n>>k;
	For(i,1,n) e[i].clear();
	Rep(i,1,n,u,v){
		cin>>u>>v;
		e[u].pb(v),e[v].pb(u);
	}
	For(i,1,n) cin>>a[i];
	if(k==0){
		mint ans=n;
		For(u,1,n){
			rta=a[u];
			mint res=0;
			for(auto v:e[u]){
				res+=dfs1(v,u,1);
			}
			ans+=res;
		}
		cout<<ans.x<<endl;
	}else if(k>0||(k<0&&(k&1))){
		mint ans=n;
		dfs(1,0);
		For(i,1,n)For(j,i+1,n){
			int LCA=lca(i,j);
			int dis=dep[i]+dep[j]-2*dep[LCA];
			if(dis+k==abs(a[i]-a[j])){
				// cout<<i<<" "<<j<<endl;
				ans+=1;
			}
		}
		cout<<ans.x<<endl;
	}else{
		mint ans=n;
		dfs(1,0);
		For(i,1,n)For(j,i+1,n){
			int LCA=lca(i,j);
			int dis=dep[i]+dep[j]-2*dep[LCA];
			if(dis+k==abs(a[i]-a[j])){
				// cout<<i<<" "<<j<<endl;
				ans+=1;
			}
		}
		cout<<ans.x+1<<endl;
	}
}signed main(){
	ios::sync_with_stdio(0),cin.tie(nullptr),cout.tie(nullptr);
	int t=read();while(t--){
		MAIN();
	}
	return 0;
}