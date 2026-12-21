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
ll a[N],b[N],c[N],dd1[N],dd2[N];
int h[N],e[N<<1],ne[N<<1],idx;
inline void addedge(int u,int v){
    e[idx]=v;
    ne[idx]=h[u];
    h[u]=idx++;
}
ll ans;
ll dfs(int p,int f){
    b[p]=max(0LL,a[p]);
    c[p]=max(0LL,-a[p]);
    for(int i=h[p];~i;i=ne[i]){
        int j=e[i];
        if(j==f) continue;
        dfs(j,p);
    }
    ll mx1=0,mx2=0;
    for(int i=h[p];~i;i=ne[i]){
        int j=e[i];
        if(j==f) continue;
        ll tmp=dd1[j];
        if(tmp>mx1){
            mx2=mx1;
            mx1=tmp;
        }
        else mx2=max(mx2,tmp);
        tmp=dd2[j];
        if(tmp>mx1){
            mx2=mx1;
            mx1=tmp;
        }
        else mx2=max(mx2,tmp);
    }
    // cout<<p<<" "<<mx1<<" "<<mx2<<'\n';
    // cout<<vec.size()<<'\n';
    if(p==1) return mx1+mx2+b[p]+c[p];
    ll tmp1=b[p]-b[f],tmp2=c[p]-c[f];
    dd1[p]=max(0LL,mx2+min(tmp1,tmp2));
    dd2[p]=max(0LL,mx1+max(tmp1,tmp2));
    return 0;
}
inline void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        h[i]=-1;
    }
    idx=0;
    for(int i=2;i<=n;i++){
        int u,v;
        cin>>u>>v;
        addedge(u,v);
        addedge(v,u);
    }
    ans=dfs(1,0);
    // cout<<1<<" "<<b[1]<<" "<<c[1]<<'\n';
    cout<<ans<<'\n';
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