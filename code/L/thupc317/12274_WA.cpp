#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mo=1e9+7;
const int N=2e3+99;
vector<int>e[N];
int T, n;
ll K;
struct Node{
    int i;
    ll a;
    bool operator < (const Node&x)const{
        if(a!=x.a)return a<x.a;
        else return i<x.i;
    }
}a[N];
ll A[N];
ll g[N],d[N];
int stk[N], top, vis[N];
inline void dfs(int u,int fa){
    d[u]=d[fa]+1;
    stk[++top]=u;
    if(top-K>0)g[u]=A[u]-d[stk[top-K]]-K,vis[u]=1;
    else vis[u]=0;
    for(int v:e[u])if(v!=fa)dfs(v,u);
    top--;
}
unordered_map<ll,ll>Tong;
inline ll solve(int I){
    for(int i=1;i<=n;i++)vis[i]=d[i]=0;
    Tong.clear();
    int u=a[I].i;
    top=0;
    dfs(u,0);
    ll cur=1;
    for(int i=I+1;i<=n;i++)if(a[i].a-a[I].a==d[a[i].i]-d[u]-K*2){
        ll f=1;
        f+=Tong[a[i].a-d[a[i].i]];
        if(vis[a[i].i])(Tong[g[a[i].i]]+=f)%=mo;
        (cur+=f)%=mo;
    }
    return (cur%mo+mo)%mo;
}
ll Tmp=0;
inline void Dfs(int u,int fa,int r){
    d[u]=d[fa]+1;
    Tmp+=(abs(a[u].a-a[r].a)==d[u]-1-K);
    for(int v:e[u])if(v!=fa)Dfs(v,u,r);
}
ll cg[N];
inline void sol(int u, int fa, ll val){
    d[u]=d[fa]+1;
    if(a[u].a+d[u]==val)(Tong[a[u].a+d[u]]+=cg[u])%=mo,(Tmp+=cg[u])%=mo;
    for(int v:e[u])if(v!=fa){
        if(a[v].a+d[u]+1==val)cg[v]=Tong[val];
        else cg[v]=0;
        sol(v,u,val);
    }
    if(a[u].a+d[u]==val)(Tong[a[u].a+d[u]]+=mo-cg[u])%=mo;
}
int main(){
    for(scanf("%d",&T);T--;){
        scanf("%d %lld",&n,&K),K=-K;
        Tong.clear(),top=Tmp=0;
        for(int i=1;i<=n;i++)e[i].clear(),A[i]=g[i]=d[i]=stk[i]=vis[i]=0,cg[i]=0;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        for(int i=1;i<=n;i++)cin>>a[i].a,a[i].i=i,A[i]=a[i].a;
        if(K==0){
            Tong.clear(), Tmp=0;
            for(int i=1;i<=n;i++)cg[i]=1,sol(i,0,a[i].a-1);
            Tong.clear();
            for(int i=1;i<=n;i++)cg[i]=1,sol(i,0,a[i].a+1);
            cout<<(Tmp%mo+mo)%mo<<endl;
        }
        else if(K>0&&(K%2==0)){
            K>>=1;
            sort(a+1,a+n+1);
            ll ans=0;
            for(int i=1;i<=n;i++)(ans+=solve(i))%=mo;
            cout<<(ans%mo+mo)%mo<<endl;
        }
        else if(K<0||(K%2==1)){
            Tmp=0;
            for(int i=1;i<=n;i++)Dfs(i,0,i);
            cout<<(Tmp*(mo+1>>1)%mo+n)%mo<<endl;
        }
    }
    return 0;
}