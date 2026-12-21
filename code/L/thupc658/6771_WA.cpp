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
const int N=3e5+5,M=(1<<20)+5,K=1000+5,mod=1e9+7,Mod=mod-1;const db eps=1e-9;const int INF=1e9+7;mt19937 rnd(28382);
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
int n,k,A[N],B[N],id[N];
vector<int> S[N];
vector<int> G1[N],G2[N];
int st[N],sh;
int d[N],len;
namespace bit{
	int f[N];
	void add(int x,int y){while(x<=n) f[x]+=y, x+=x&-x;}
	int qry(int x){int ans=0;while(x) ans+=f[x],x-=x&-x; return ans;}
}
void build(int x,int La,int rt){
	st[++sh]=x; d[x]=d[La]+1;
	if(k%2==0&&k<=0&&sh>len&&A[x]-A[rt]==d[x]-1+k&&B[x]>B[rt]){
		G1[st[sh-len]].push_back(x);
		if(len>0) G2[st[sh-len+1]].push_back(x);
	}
	for(int i:S[x]) if(i^La) build(i,x,rt);
	sh--;
}
ll ans;
ll pw[N];
void dfs(int x,int La,int rt){
	for(int i:G1[x]){
		if(B[i]>B[rt]) bit::add(B[i],1);
	}
	for(int i:G2[x]){
		if(B[i]>B[rt]) bit::add(B[i],-1);
	}
	// cerr<<B[x]<<' '<<B[rt]<<' '<<x<<' '<<rt<<' '<<A[x]-A[rt]+k<<' '<<d[x]<<'\n';
	if(B[x]>B[rt]&&d[x]-1+k==A[x]-A[rt]){
		if(!k){
			// cerr<<bit::qry(B[x]-1)<<'\n';
			ans+=pw[bit::qry(B[x]-1)];
		}else{		
			ans++;
			ans+=bit::qry(B[x]);
		}
	}
	for(int i:S[x]) if(i^La) dfs(i,x,rt);
	
	for(int i:G1[x]){
		if(B[i]>B[rt]) bit::add(B[i],-1);
	}
	for(int i:G2[x]){
		if(B[i]>B[rt]) bit::add(B[i],1);
	}
}
void Solve(){
	scanf("%d%d",&n,&k); len=-k/2;
	for(int i=pw[0]=1;i<=n;i++) pw[i]=pw[i-1]*2%mod;
	for(int i=1;i<=n;i++) S[i].clear();
	for(int i=1;i<n;i++){
		int x,y; scanf("%d%d",&x,&y);
		S[x].push_back(y); S[y].push_back(x);
	}
	for(int i=1;i<=n;i++) scanf("%d",&A[i]);
	iota(id+1,id+n+1,1); sort(id+1,id+n+1,[](int x,int y){return A[x]<A[y];});
	for(int i=1;i<=n;i++) B[id[i]]=i;
	ans=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) G1[j].clear(), G2[j].clear();
		build(i,0,i);
		dfs(i,0,i);
		ans++;
	}
	printf("%lld\n",ans%mod);
}
int main(){
	int t=1;
	scanf("%d",&t);
	while(t--) Solve();
}