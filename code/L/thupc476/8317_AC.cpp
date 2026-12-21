#include<bits/stdc++.h>
using namespace std;
#define rd(i,n) for(int i=0;i<n;i++)
#define rp(i,n) for(int i=1;i<=n;i++)
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=b;i>=a;i--)
#define vt vector
#define pb push_back
typedef long long ll;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef unsigned long long ull;
const int N=2005;
const int P=1000000007;
ll n,k,h,a[N],x,y,dis[N][N],fah[N];
ll d[N],cur[N],m,f[N],cnt[N],inv[N];
vt<int>G[N];
inline ll fpow(ll a,ll p){
    ll res=1,cur=a;
    rep(i,0,30){
        if(p>>i&1)res=res*cur%P;
        cur=cur*cur%P;
    }
    return res;
}
inline void dfs1(int x,int p,int s){
    dis[s][x]=dis[s][p]+1;
    for(auto i:G[x])if(i!=p)dfs1(i,x,s);
}
inline void dfs2(int x,int p,int s){
    d[x]=d[p]+1,cur[d[x]]=x;
    if(d[x]>=h&&(a[x]>a[s]||(a[x]==a[s]&&x>s))&&a[x]-a[s]==d[x]+k){
        fah[x]=cur[d[x]-h+1];
        cnt[fah[x]]++;
    //    cout<<s<<" + "<<x<<' '<<fah[x]<<' '<<d[x]-h+1<<' '<<d[x]<<endl;
    }
    for(auto i:G[x])if(i!=p){
        dfs2(i,x,s);
    }
}
inline void dfs3(int x,int p,int s){
    for(auto i:G[x])if(i!=p){
        dfs3(i,x,s);
    }
    ll res=1;
    for(auto i:G[x])if(i!=p){
        res=res*(1+cnt[i])%P;
    }
    f[x]=(res-1+P)%P;
    for(auto i:G[x])if(i!=p){
        f[x]=(f[x]+f[i]*res%P*inv[1+cnt[i]]%P)%P;
    }
}
inline void dfs20(int x,int p,int s){
    d[x]=d[p]+1,cur[d[x]]=x;
    if(d[x]>h&&(a[x]>a[s]||(a[x]==a[s]&&x>s))&&a[x]-a[s]==d[x]+k){
        cnt[x]++;
    }
    for(auto i:G[x])if(i!=p){
        dfs20(i,x,s);
    }
}
inline void dfs30(int x,int p,int s){
    for(auto i:G[x])if(i!=p){
        dfs30(i,x,s);
    }
    f[x]=cnt[x];
    for(auto i:G[x])if(i!=p){
        f[x]=(f[x]+f[i]*(cnt[x]+1)%P)%P;
    }
}
inline void solve(){
    cin>>n>>k;
    rp(i,n)G[i].clear();
    rp(i,n-1){
        cin>>x>>y;
        G[x].pb(y);
        G[y].pb(x);
    }
    rp(i,n)cin>>a[i];
    rp(i,n)inv[i]=fpow(i,P-2);
    rp(i,n){
        dis[i][0]=-1;
        dfs1(i,0,i);
    }
    ll ans=n;
    if(k>0||k%2!=0){
        rp(i,n)rep(j,i+1,n)if(abs(a[i]-a[j])==dis[i][j]+k)ans++;
        cout<<ans<<'\n';
        return;
    }
    h=-k/2;
    rp(i,n){
        rp(j,n)cnt[j]=0;
        d[0]=-1;
        if(k==0){
            dfs20(i,0,i);
            dfs30(i,0,i);
        }else{
            dfs2(i,0,i);
            dfs3(i,0,i);
        }
        ans=(ans+f[i])%P;
    }
    cout<<ans<<'\n';
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int t;
    cin>>t;
    rd(_,t)solve();
    return 0;
}