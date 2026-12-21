#include<bits/stdc++.h>
#define eb emplace_back
#define ls p<<1
#define rs p<<1|1
#define mid (l+r>>1)
#define fi first
#define se second
using namespace std;
const int N=2e5+10;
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
// int a[N];
string a,b;
int cnta[30],cntb[30];
inline void solve(){
    cin>>a>>b;
    for(int i=0;i<26;i++) cnta[i]=cntb[i]=0;
    for(int i=0;i<a.size();i++){
        cnta[a[i]-'a']++;
    }
    for(int i=0;i<b.size();i++){
        cntb[b[i]-'a']++;
    }
    bool flag=true;
    for(int i=0;i<26;i++){
        if(cnta[i]%2!=cntb[i]%2) flag=false;
    }
    if(flag) cout<<"1";
    else cout<<"0";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T=1;
    cin>>T;
    while(T--) solve();
}