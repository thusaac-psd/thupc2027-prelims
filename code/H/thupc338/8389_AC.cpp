#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ull unsigned long long
#define pii pair<int,int>
#define pll pair<long long,long long>
#define fir first
#define INF (1e15)
#define sec second
#define pb push_back
#define eb emplace_back

const int N=2e6+9,M=3.6e6+9;
const int base=251,MOD=1e9+7;
const double eps=1e-9;
inline void chkmax(int &x,int y){x=x<y?y:x;}
inline void chkmin(int &x,int y){x=x<y?x:y;}
inline void chkmax(ll &x,ll y){x=x<y?y:x;}
inline void chkmin(ll &x,ll y){x=x<y?x:y;}
inline int lowbit(int x){return x&(-x);}
int qpow(int a,int b,int p){
    int ret=1;
    while(b){
        if(b&1) ret=1ll*ret*a%p;
        a=1ll*a*a%p;
        b>>=1;
    }
    return ret;
}

int n; ll x[N],a[N],b[N],p1[N],p2[N];
vector<int> G[N];
void upd(int u,ll x){
    if(x>=p1[u]) p2[u]=p1[u],p1[u]=x;
    else if(x>p2[u]) p2[u]=x;
}
void dfs(int u,int fa){
    p1[u]=p2[u]=0;
    for(auto v:G[u]){
        if(v==fa) continue;
        dfs(v,u);
        ll t1=p1[v]-min(a[u]-a[v],b[u]-b[v]);
        ll t2=p2[v]-max(a[u]-a[v],b[u]-b[v]); chkmax(t2,0);
        upd(u,t1); upd(u,t2);
    }
}
void Mian(int TestCase){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>x[i];
    for(int i=1;i<=n;++i)
        a[i]=max(0ll,x[i]),b[i]=max(0ll,-x[i]);
    for(int i=1;i<n;++i){
        int u,v; cin>>u>>v;
        G[u].pb(v); G[v].pb(u);
    }
    dfs(1,0); cout<<p1[1]+p2[1]+labs(x[1])<<'\n';
}
void Mianclr(){
    for(int i=1;i<=n;++i) G[i].clear();
    for(int i=1;i<=n;++i) a[i]=b[i]=x[i]=0;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    //freopen("recall.in","r",stdin);
    //freopen("recall.out","w",stdout);

    int c=0,T=1; cin>>T;
    while(T--){
		Mian(c);
		Mianclr();
	}
}
