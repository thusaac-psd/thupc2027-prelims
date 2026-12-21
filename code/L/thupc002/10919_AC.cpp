#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=1e9+7;
int T,n,K,x,y,a[2010];
vector<int> e[2010];
void add(int a,int b){
    e[a].push_back(b);
    e[b].push_back(a);
}
int ans=0,rt,len[2010],pw[2010];
void dfs(int u,int f){
    if(u!=rt&&llabs(a[rt]-a[u])==len[u]+K){
        ans++;
    }
    for(int v:e[u]){
        if(v==f) continue;
        len[v]=len[u]+1;
        dfs(v,u);
    }
}
int calc=0,sum[2010];
int C[2010][2010];
void init(){
    sum[0]=1;
    pw[0]=1;
    for(int i=1;i<=2000;i++){
        sum[i]=sum[i-1]*2%mod;
        pw[i]=sum[i];
    }
    for(int i=0;i<=2000;i++) sum[i]--;
}
void DFS(int u,int f,int lstnd){
    for(int v:e[u]){
        if(v==f) continue;
        len[v]=len[u]+1;
        if(a[lstnd]-a[v]==len[v]-len[lstnd]+K){
            calc++;
            if(calc>=3){
                ans+=sum[calc-2];
                ans%=mod;
            }
            DFS(v,u,v);
            calc--;
        }
        else{
            DFS(v,u,lstnd);
        }
    }
}
int dp[2010],Point[2010],my[2010],cnt[2010];
void getlen(int u,int f){
    if(len[u]-K/2-1<=n) Point[len[u]-K/2-1]=u;
    if(len[u]>=-K/2-1) my[u]=Point[len[u]];
    else my[u]=0;
    for(int v:e[u]){
        if(v==f) continue;
        len[v]=len[u]+1;
        getlen(v,u);
    }
}
int pre[2010],suf[2010];
void getans(int u,int f){
    int sum=0,nw=1;
    for(int v:e[u]){
        if(v==f) continue;
        pre[v]=nw;
        nw=nw*(cnt[v]+1)%mod;
    }
    nw=1;
    for(int i=e[u].size()-1;i>=0;i--){
        int v=e[u][i];
        if(v==f) continue;
        suf[v]=nw;
        nw=nw*(cnt[v]+1)%mod;
    }
    for(int v:e[u]){
        if(v==f) continue;
        sum-=cnt[v];
        getans(v,u);
        dp[u]=(dp[u]+pre[v]*suf[v]%mod*dp[v]%mod)%mod;
        sum+=cnt[v];
    }
    dp[u]=(dp[u]+nw-1)%mod;
}
bool vis[2010];
void Solve(){
    cin>>n>>K;
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++){
        cin>>x>>y;
        add(x,y);
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    if(K>0||(K&1)){
        ans=0;
        for(rt=1;rt<=n;rt++) len[rt]=0,dfs(rt,0);
        ans/=2;
        ans+=n;
        cout<<ans<<"\n";
        return;
    }
    if(K==0){
        ans=0;
        for(rt=1;rt<=n;rt++) len[rt]=0,dfs(rt,0);
        ans/=2;
        ans+=n;
        for(rt=1;rt<=n;rt++) len[rt]=0,calc=1,DFS(rt,0,rt);
        cout<<ans<<"\n";
        return;
    }
    ans=0;
    ans+=n;
    for(int rt=1;rt<=n;rt++){
        len[rt]=0;
        getlen(rt,0);
        for(int i=1;i<=n;i++) cnt[i]=dp[i]=0;
        for(int i=1;i<=n;i++){
            if(a[rt]<a[i]||(a[rt]==a[i]&&rt>i)){
                vis[i]=0;continue;
            }
            if(a[rt]-a[i]==len[i]+K) vis[i]=1;
            else vis[i]=0;
            if(my[i]&&vis[i]) cnt[my[i]]++;
        }
        getans(rt,0);
        for(int v:e[rt]) ans=(ans+dp[v])%mod;
    }
    cout<<ans<<"\n";
}
signed main(){
    init();
    cin.tie(0),cout.tie(0);ios::sync_with_stdio(false);
    cin>>T;while(T--) Solve();
    return 0;
}