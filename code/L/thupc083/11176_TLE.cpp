#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N=2010,mod=1e9+7;
int qpow(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
vector<int>g[N],e[N];
int a[N],f[N],dep[N],dp[N];
int to[N][22],fg[N],son[N];
int n,k,rt,ans;
void add(int &x,int y){
    x+=y;
    x=(x>=mod?x-mod:x);
}
void dfs1(int u,int fa){
    for(auto v:g[u]){
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        dfs1(v,u);
        add(f[u],f[v]);
    }
    if(a[u]-a[rt]==dep[u]&&u!=rt)
        f[u]=(f[u]*2+1)%mod;
}
void dfs2(int u,int fa){
    for(auto v:g[u]){
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        dfs2(v,u);
    }
    if((a[u]>a[rt]||(a[u]==a[rt]&&u>rt))&&a[u]-a[rt]==dep[u]+k)
        add(ans,1);
}
int getk(int u,int l){
    if(l>n)return 0;
    for(int i=0;i<=12;i++)
        if(l&(1<<i))
            u=to[u][i];
    return u;
}
void dfs3(int u,int fa){
    to[u][0]=fa;
    for(int i=1;i<=12;i++)to[u][i]=to[to[u][i-1]][i-1];
    for(auto v:g[u]){
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        dfs3(v,u);
    }
}
void dfs4(int u,int fa){
    int al=1;
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs4(v,u);
        al=al*(son[v]+1)%mod;
        add(dp[u],dp[v]);
    }
    for(auto v:g[u]){
        if(v==fa)continue;
        int s=dp[v];
        int tmp=al%mod*qpow(son[v]+1,mod-2)%mod;
        if(tmp!=1)
            f[u]=(f[u]+s*(tmp-1)%mod)%mod;
    }
    add(f[u],(al+mod-1)%mod);
    add(dp[u],f[u]);
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        for(int i=1;i<=n;i++)cin>>a[i];
        if(k==0){
            ans=n;
            for(int i=1;i<=n;i++){
                rt=i;
                dfs1(i,0);
                add(ans,f[i]);
                for(int j=1;j<=n;j++)f[j]=dep[j]=0;
            }
            cout<<ans<<'\n';
        }else if(k>0||(-k)%2==1){
            ans=n;
            for(int i=1;i<=n;i++){
                rt=i;
                dfs2(i,0);
                for(int j=1;j<=n;j++)dep[j]=0;
            }
            cout<<ans<<'\n';
        }else{
            ans=n;
            int len=(-k)/2;
            for(int i=1;i<=n;i++){
                rt=i;
                dfs3(i,0);
                for(int j=1;j<=n;j++){
                    if((a[j]>a[i]||(a[j]==a[i]&&j>i))&&a[j]-a[i]==dep[j]+k){
                        fg[j]=1;
                        int u=getk(j,len-1);
                        if(u!=0)son[u]++;    
                    }         
                    int u=getk(j,len);
                    if(u!=0)e[u].push_back(j); 
                }
                dfs4(i,0);
                // cout<<i<<' '<<dp[i]<<'\n';
                add(ans,dp[i]);
                for(int j=1;j<=n;j++)f[j]=dp[j]=dep[j]=son[j]=fg[j]=0,e[j].clear();
                for(int j=1;j<=n;j++){
                    for(int l=0;l<=12;l++)
                        to[j][l]=0;
                }
            }
            cout<<ans<<'\n';
        }
        for(int i=1;i<=n;i++)g[i].clear();
    }
    return 0;
}
/*
1
5 -2
2 1
3 2
4 3
5 1
-2 -1 1 0 -2 
*/