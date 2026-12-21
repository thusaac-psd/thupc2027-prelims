#include<bits/stdc++.h>
#define Gc() getchar()
#define Me(x,y) memset(x,y,sizeof(x))
#define Mc(x,y) memcpy(x,y,sizeof(x))
#define d(x,y) ((m)*(x-1)+(y))
#define R(n) (rnd()%(n)+1)
#define Pc(x) putchar(x)
#define LB lower_bound
#define UB upper_bound
#define fi first
#define se second
#define eb emplace_back
#define all(x) x.begin(),x.end()
using namespace std;using ll=long long;using db=double;using lb=long db;using ui=unsigned;using ull=unsigned long long;using pii=pair<int,int>;
const int N=1e5+5,M=N*4+5,K=1000+5,mod=998244353,Mod=mod-1;const db eps=1e-9;const ll INF=ll(1e18)+7;mt19937 rnd(28382);
#define Tp template<typename T>
#define Ts template<typename T,typename... Ar>
namespace Debug{
	Tp void _debug(char* f,T t){cerr<<f<<'='<<t<<endl;}
	Ts void _debug(char* f,T x,Ar... y){while(*f!=',') cerr<<*f++;cerr<<'='<<x<<",";_debug(f+1,y...);}
	#ifdef LOCAL
	#define gdb(...) _debug((char*)#__VA_ARGS__,__VA_ARGS__)
	#else 
	#define gdb(...) void()
	#endif
}using namespace Debug;
int n,q;
ll C[N],T[N];
namespace DS{
	#define ls v<<1
	#define rs v<<1|1
	int f[M],flag[M];
	pair<ll,int> gw[M];
	void up(int v){
		f[v]=min(f[ls],f[rs])+flag[v];
	}
	void init(int l=0,int r=n,int v=1){
		flag[v]=0;
		if(l==r){
			f[v]=n-l;
			gw[v]=make_pair(INF+1,0);
			return;
		}
		int m=l+r>>1;
		init(l,m,ls); init(m+1,r,rs);
		up(v);
	}
	void pushf(int v,int w){
		flag[v]+=w; f[v]+=w;
	}
	void modify(int x,int y,int w,int l=0,int r=n,int v=1){
		if(x<=l&&r<=y) return pushf(v,w);
		int m=l+r>>1;
		x<=m&&(modify(x,y,w,l,m,ls),0); y>m&&(modify(x,y,w,m+1,r,rs),0); up(v);
	}
	int findx(int w=0,int l=0,int r=n,int v=1){
		if(l==r){
			return f[v]<w?l:-1;
		}
		int m=l+r>>1; w-=flag[v];
		if(f[rs]<w) return findx(w,m+1,r,rs);
		return findx(w,l,m,ls);
	}
	multiset<ll> g[N];
	pair<ll,int> qry(int x,int y,int l=0,int r=n,int v=1){
		if(x<=l&&r<=y) return gw[v]; int m=l+r>>1;
		return min(x<=m?qry(x,y,l,m,ls):make_pair(INF+1,0),y>m?qry(x,y,m+1,r,rs):make_pair(INF+1,0));
		// pair<ll,int> ans=make_pair(INF+1,0);
		// for(int i=x;i<=y;i++) if(!g[i].empty()){
		// 	ans=min(ans,make_pair(*g[i].begin(),i));
		// }
		// return ans;
	}
	void add(int c,ll t,int l=0,int r=n,int v=1){
		if(l==r){
			g[c].insert(t);
			gw[v]=(g[c].empty()?make_pair(INF+1,0):make_pair(*g[c].begin(),l));
			return;
		}
		int m=l+r>>1; c<=m?add(c,t,l,m,ls):add(c,t,m+1,r,rs); 
		gw[v]=min(gw[ls],gw[rs]);
	}
	void del(int c,ll t,int l=0,int r=n,int v=1){
		if(l==r){
			g[c].erase(g[c].lower_bound(t));
			gw[v]=(g[c].empty()?make_pair(INF+1,0):make_pair(*g[c].begin(),l));
			return;
		}
		int m=l+r>>1; c<=m?del(c,t,l,m,ls):del(c,t,m+1,r,rs); 
		gw[v]=min(gw[ls],gw[rs]);
	}
	#undef ls
	#undef rs
}
void addDS(int c,ll t){
	DS::add(c,t);
	DS::modify(0,c,-1);
}
void delDS(int c,ll t){
	DS::del(c,t);
	DS::modify(0,c,1);
}
namespace Tree{
	#define ls v<<1
	#define rs v<<1|1
	vector<pair<ll,ll> > S[M];
	void add(int x,int y,pair<int,ll> w,int l=0,int r=q,int v=1){
		if(x<=l&&r<=y){
			S[v].push_back(w);
			return;
		}
		int m=l+r>>1;
		x<=m&&(add(x,y,w,l,m,ls),0); y>m&&(add(x,y,w,m+1,r,rs),0);
	}
	void walk(ll ans=0,int l=0,int r=q,int v=1){
		vector<tuple<int,ll,int> > st;
		for(auto [c,t]:S[v]){
			addDS(c,t);
			st.emplace_back(c,t,1);
			// cerr<<c<<' '<<t<<' '<<p<<'\n';
			if(DS::f[1]<0){
				int p=DS::findx();
				auto mi=DS::qry(p,n);
				// cerr<<mi.fi<<' '<<mi.se<<'\n';
				ans=max(ans,mi.fi);
				delDS(mi.se,mi.fi);
				st.emplace_back(mi.se,mi.fi,-1);
			}
		}
		// cerr<<l<<'\n';
		if(l==r){
			printf("%lld\n",ans==INF?-1ll:ans);
		}else{
			int m=l+r>>1;
			walk(ans,l,m,ls); walk(ans,m+1,r,rs);

		}
		reverse(all(st));
		for(auto [c,t,flag]:st){
			if(flag==1) delDS(c,t);
			else addDS(c,t);
		}
	}
	#undef ls
	#undef rs
}
int ti[N];
void Solve(){
	scanf("%d%d",&n,&q);
	for(int i=1;i<=n;i++){
		scanf("%lld%lld",&C[i],&T[i]);
		C[i]=min(C[i],1ll*n);
		if(T[i]==-1) T[i]=INF;
		ti[i]=0;
	}
	for(int i=1;i<=q;i++){
		int id;
		ll c,t;
		scanf("%d%lld%lld",&id,&c,&t);
		c=min(c,1ll*n);
		if(t==-1) t=INF;
		Tree::add(ti[id],i-1,make_pair(C[id],T[id]));
		ti[id]=i;
		C[id]=c;T[id]=t;
	}
	for(int i=1;i<=n;i++) Tree::add(ti[i],q,make_pair(C[i],T[i]));
	DS::init();
	Tree::walk();
}
int main(){
	int t=1;
	// scanf("%d",&t);
	while(t--) Solve();
}