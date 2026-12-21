#include<bits/stdc++.h>
#define eb emplace_back
#define ls p<<1
#define rs p<<1|1
#define mid (l+r>>1)
#define fi first
#define se second
using namespace std;
const int N=2e6+10;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
const ll mod=1e9+7;
// const ll mod=998244353,mrt=3;
inline ll qpow(ll a,ll b){
    ll res=1;
    while(b){
        if(b&1) (res*=a)%=mod;
        b>>=1;
        (a*=a)%=mod;
    }
    return res;
}
// inline ll C(ll n,ll m){
//     return (n>=m?jc[n]*inv[m]%mod*inv[n-m]%mod:0);
// }
// inline void initbinom(int n){
//     jc[0]=1;
//     for(int i=1;i<=n;i++) jc[i]=jc[i-1]*i%mod;
//     inv[n]=qpow(jc[n],mod-2);
//     for(int i=n;i>=1;i--) inv[i-1]=inv[i]*i%mod;
// }
struct DSU{
    vector<int> fa,siz;
    // stack<pii> stk;
    DSU(int n){
        fa.resize(n+1,0);
        siz.clear();
        siz.assign(n+1,1);
        for(int i=1;i<=n;i++) fa[i]=i;
        // stk.clear()
    }
    int find(int x){return x^fa[x]?fa[x]=find(fa[x]):x;}
    // int find2(int x){return x^fa[x]?find2(fa[x]):x;}
    inline bool merge(int x,int y){
        x=find(x),y=find(y);
        if(x==y) return false;
        if(siz[x]>siz[y]) swap(x,y);
        fa[x]=y;
        // stk.push({x,y});
        siz[y]+=siz[x];
        return true;
    }
};
int n;
ll a[N],b[N],c[N];
vector<int> G[N];
ll ans;
void dfs(int p,int f){
    b[p]=max(0LL,-a[p]);
    c[p]=max(0LL,a[p]);
    for(auto j:G[p]){
        if(j==f) continue;
        dfs(j,p);
    }
    ll mx1=0,mx2=0;
    for(auto j:G[p]){
        if(j==f) continue;
        ll tmp=b[j]-b[p];
        if(tmp>mx1){
            mx2=mx1;
            mx1=tmp;
        }
        else mx2=max(mx2,tmp);
        tmp=c[j]-c[p];
        if(tmp>mx1){
            mx2=mx1;
            mx1=tmp;
        }
        else mx2=max(mx2,tmp);
    }
    // cout<<vec.size()<<'\n';
    ll vto=mx2;
    b[p]+=vto;
    c[p]+=vto;
    for(auto j:G[p]){
        if(j==f) continue;
        ans+=max(0LL,b[j]-b[p])+max(0LL,c[j]-c[p]);
        // cout<<j<<" "<<max(0LL,b[j]-b[p])<<" "<<max(0LL,c[j]-c[p])<<'\n';
    }
}
inline void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        G[i].clear();
    }
    for(int i=2;i<=n;i++){
        int u,v;
        cin>>u>>v;
        G[u].eb(v);
        G[v].eb(u);
    }
    ans=0;
    dfs(1,0);
    // cout<<1<<" "<<b[1]<<" "<<c[1]<<'\n';
    ans+=b[1]+c[1];
    ll aans=ans;
    ans=0;
    int time=15;
    mt19937 rnd(rand());
    while(time--){
        int rt=rnd()%n+1;
        ans=0;
        dfs(rt,0);
        ans+=b[rt]+c[rt];
        aans=min(aans,ans);
    }
    cout<<aans<<'\n';
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    srand(time(0));
    int T=1;
    cin>>T;
    while(T--) solve();
}