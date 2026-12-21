#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
ll rng(ll x,ll y){ return x+rnd()%(y-x+1); }
const ull mod = (ull)1e16 + 2137, base = 131;
inline ll read(){
	ll x=0, f=1; int ch=getchar();
	while(ch<'0' || ch>'9') { if(ch=='-') f=-1; ch=getchar(); }
	while(ch>='0' && ch<='9') x=x*10+ch-'0', ch=getchar();
	return x*f;
}
inline int lg2(int x){ return 31^__builtin_clz(x); }
inline ll lg2(ll x){ return 63^__builtin_clzll(x); }
template<typename T>inline void addmod(T &x){ if(x >= mod) x -= mod; }
template<typename T>inline void chkmax(T &a,T b){ a=max(a,b); }
template<typename T>inline void chkmin(T &a,T b){ a=min(a,b); }
const int M = 1.6e7;

int n,cnt;
gp_hash_table<ull,int>mp;

string s[150005];
ull pw[M];

int len[M];

struct Edge{
	int to,nxt;
}e[2*M];
int hd[M], tot;

void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=hd[u];
	hd[u]=tot;
}

struct Graph{
	struct Edge{
		int to,nxt;
	}e[M];
	int hd[M], tot;
	void add(int u,int v){
		e[++tot].to=v;
		e[tot].nxt=hd[u];
		hd[u]=tot;
	}
}G;

bool ban[M],vis[M],vis2[M];
int dfn[M],low[M],tim,stk[M],bel[M],tp,colt;

void tarjan(int x){
	dfn[x]=low[x]=++tim;
	stk[++tp]=x; vis[x]=1;

	for(int i=hd[x];i;i=e[i].nxt){
		int y=e[i].to;
		if(ban[y])continue;
		if(!dfn[y]){
			tarjan(y);
			chkmin(low[x],low[y]);
		}else if(vis[y])
			chkmin(low[x],dfn[y]);
	}
	if(low[x]==dfn[x]){
		++colt;
		do{
			int t=stk[tp];
			bel[t]=colt;
		}while(stk[tp--]!=x);
	}
}

int seq[150005],tl;
int id[M];

bool check(int x){
	for(int i=n+1;i<=cnt;i++)ban[i]=(len[i]<x);
	fill(dfn+1,dfn+cnt+1,0);
	fill(vis+1,vis+cnt+1,0);
	tim=tp=colt=0;
	for(int i=1;i<=cnt;i++)if(!ban[i] && !dfn[i]){
		tarjan(i);
	}
	fill(vis+1,vis+colt+1,0);
	tl=0;
	for(int i=2;i<=n;i++)
		if(bel[i]!=bel[i-1])return false;
	return true;
}
void procedure(){
	cin>>n;
	pw[0]=1;
	for(int i=1;i<M;i++)pw[i]=pw[i-1]*base%mod;
	int mn=M;
	for(int i=1;i<=n;i++)cin>>s[i],chkmin(mn,(int)s[i].size());

	cnt=n;
	for(int i=1;i<=n;i++){
		ull now=0;
		for(int j=0;j<s[i].size();j++){
			now=(now*base+s[i][j])%mod;
			int x=mp[now];
			if(!x){
				len[x=mp[now]=++cnt]=j+1;
			}
			add(x,i); 
		}
	}

	for(int i=1;i<=n;i++){
		ull now=0; int sz=s[i].size();
		for(int j=sz-1;j>=0;j--){
			now=(now+s[i][j]*pw[sz-j-1])%mod;
			if(mp.find(now)!=mp.end()){
				int x=mp[now];
				add(i,x);
				G.add(x,i);
			}
		}
	}
	int L=1,R=mn,ans=0;
	while(L<=R){
		int M=(L+R)>>1;
		if(check(M)){
			ans=M;
			L=M+1;
		}else
			R=M-1;
	}
	printf("%d\n",ans);
}
int main(){
	#ifdef LOCAL
		assert(freopen("test.in","r",stdin));
		assert(freopen("test.out","w",stdout));
	#endif
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	ll T=1;
	// math_init();
	while(T--) procedure();
	return 0;
}