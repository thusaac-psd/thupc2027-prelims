#include<bits/stdc++.h>
#define ll long long
#define inf 1000000000000000000ll
using namespace std;
const int N=2000005;
int n;
int a[N];
vector<int>e[N];
struct node{
    int l,r;
    ll val;
    friend node merge(const node& x,const node& y){
        node res;
        res.l=max(x.l,y.l);
        res.r=min(x.r,y.r);
        if(res.l<=res.r)
            res.val=x.val+y.val;
        else{
            swap(res.l,res.r);
            res.val=x.val+y.val+res.r-res.l;
        }
        return res;
    }
    ll query(){
        ll res=val;
        if(r<0) res+=-r;
        if(l>0) res+=l;
        return res;
    }
};
node dp[N];
void dfs1(int u,int pre){
    dp[u]={a[u],a[u],0};
    for(int v:e[u]){
        if(v==pre) continue;
        dfs1(v,u);
        dp[u]=merge(dp[u],dp[v]);
    }
}
ll res;
node pre[N],suf[N];
void dfs2(int u,int fa){
    res=min(res,dp[u].query());
    int st=0,ed=0;
    for(int v:e[u]){
        if(v==fa) continue;    
        if(!st) st=v;
        ed=v;
    }
    int lst=0;
    for(int v:e[u]){
        if(v==fa) continue;
        if(lst){
            if(lst==st) pre[v]=dp[lst];
            else pre[v]=merge(pre[lst],dp[lst]);
        }
        lst=v;
    }
    reverse(e[u].begin(),e[u].end());
    lst=0;
    for(int v:e[u]){
        if(v==fa) continue;
        if(lst){
            if(lst==ed) suf[v]=dp[lst];
            else suf[v]=merge(suf[lst],dp[lst]);
        }
        lst=v;
    }
    reverse(e[u].begin(),e[u].end());
    for(int v:e[u]){
        if(v==fa) continue;
        node ru=dp[u],rv=dp[v];
        dp[u]=merge(merge({a[u],a[u],0},dp[fa]),merge(pre[v],suf[v]));
        dp[v]=merge(dp[v],dp[u]);
        dfs2(v,u);
        dp[u]=ru,dp[v]=rv;
    }
}
void solve(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++)
        scanf("%d",&a[i]);
    for(int i=1;i<=n;i++)
        e[i].clear();
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    res=inf;
    for(int i=1;i<=n;i++){
        dfs1(i,0);
        res=min(res,dp[i].query());
    }
    printf("%lld\n",res);
}
int main(){
    int t;
    cin>>t;
    for(;t;--t) solve();
}