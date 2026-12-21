#include <bits/stdc++.h>
using namespace std;
namespace fastio{
    const int SZ=1<<20;
    int sgn;
    char ibuf[SZ],*p1,*p2,ch;
    #define gc() (p1==p2&&(p1=ibuf,p2=p1+fread(ibuf,1,SZ,stdin),p1==p2)?EOF:*p1++)
    inline void read(char &c){while((c=gc())&&isspace(c));} // Note: EOF==-1
    inline void read(string &s){
        s="";while((ch=gc())&&isspace(ch));
        while(!isspace(ch)) s+=ch,ch=gc();
    }
    template<typename T>inline void read(T &x){
        x=0;sgn=1;while((ch=gc())&&!isdigit(ch))if(ch=='-')sgn=-1;
        while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=gc();x*=sgn;
    }
    #undef gc
}
using fastio::read;
typedef unsigned uint;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
template<typename T>inline void chmin(T &a,T b){if(a>b)a=b;}
template<typename T>inline void chmax(T &a,T b){if(a<b)a=b;}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int N=2e6+5,MOD=998244353;
ll inf=0x3f3f3f3f3f3f3f3f;
int n;
ll a[N];
vector<int> nei[N],G[N];
struct DSU{
	int fa[N];
	void init(int n){
		fill(fa+1,fa+n+1,-1);
	}
	int find(int u){
		return fa[u]<0?u:fa[u]=find(fa[u]);
	}
	void merge(int u,int v){
		u=find(u); v=find(v);
		if(u==v) return ;
		if(fa[u]>fa[v]) swap(u,v);
		fa[u]+=fa[v]; fa[v]=u;
	}
}dsu;
int u[N],v[N];
void solve(){
	for(int i=1;i<=n;i++){
		G[i].clear();
	}
	read(n);
	bool flag0=1;
	for(int i=1;i<=n;i++){
		read(a[i]);
		flag0&=(a[i]!=0);
	}
	for(int i=1;i<n;i++){
		read(u[i]); read(v[i]);
		G[u[i]].push_back(v[i]);
		G[v[i]].push_back(u[i]);
	}
	if(flag0){
		ll ans=0;
		for(int i=1;i<=n;i++) ans+=abs(a[i]);
		for(int i=1;i<n;i++){
			if(a[u[i]]*a[v[i]]>0) ans-=min(abs(a[u[i]]),abs(a[u[i]]));
		}
		cout<<ans<<'\n';
		return ;
	}
	dsu.init(n);
	ll ans=0;
	vector<int> seq;
	vector<char> flag(n+1);
	for(int i=1;i<n;i++){
		if(a[u[i]]==0||a[v[i]]==0) flag[u[i]]=flag[v[i]]=1;
		if(a[u[i]]==0&&a[v[i]]==0){
			dsu.merge(u[i],v[i]);
		}
		else if(a[u[i]]*a[v[i]]>0){
			ans-=min(abs(a[u[i]]),abs(a[v[i]]));
		}
	}
	for(int i=1;i<=n;i++){
		nei[i].clear();
		if(!flag[i]) ans+=abs(a[i]);
		if(a[i]==0&&dsu.find(i)==i){
			seq.push_back(i);
		}
	}
	vector<ll> pa(n+1);
	auto dfs=[&](auto &&dfs,int u,int fa,int lst)->void{
		if(a[u]!=0) lst=u;
		else if(dsu.find(u)==u) pa[u]=lst;
		for(int v:G[u]){
			if(v!=fa) dfs(dfs,v,u,lst);
		}
	};
	for(int i=1;i<=n;i++){
		if(a[i]==0){
			dfs(dfs,i,-1,0);
			break;
		}
	}
	for(int i=1;i<n;i++){
		if(a[u[i]]==0&&a[v[i]]==0) continue;
		if(a[u[i]]==0){
			if(v[i]!=pa[dsu.find(u[i])]) 
				nei[dsu.find(u[i])].push_back(abs(a[v[i]]));
		}
		else if(a[v[i]]==0){
			if(u[i]!=pa[dsu.find(v[i])]) 
				nei[dsu.find(v[i])].push_back(abs(a[u[i]]));
		}
	}
//	cout<<"! "<<ans<<'\n';
	for(int i=0;i<seq.size();i++){
		int u=seq[i];
		sort(nei[u].begin(),nei[u].end());
		ll best=0,sum=0;
		for(ll x:nei[u]) best+=x;
		for(int j=(int)nei[u].size()-1;j>=0;j--){
			ll X=nei[u][j]; sum+=X;
			int cnt=nei[u].size()-j;
			if(pa[u]){
				chmin(best,X+max(0ll,X-abs(a[pa[u]]))+sum-cnt*X);
			}
			else{
				chmin(best,X*2+sum-cnt*X);
			}
		}
		ans+=best;
//		cout<<u<<": "<<best<<' ';
	}
//	cout<<'\n';
	cout<<ans<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T; read(T);
	while(T--) solve();
	return 0;
}
