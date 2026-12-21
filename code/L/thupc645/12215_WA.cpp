#include<bits/stdc++.h>
#define pl pair<long long int,long long int>
using namespace std;
constexpr long long int mod=1e9+7;
mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
long long int t,n,k,u,v,a[2005],d[2005],dis[2005][2005],ans,_2[2005],dp[2005][3];
vector<long long> e[2005],g[2005];
vector<long long> nxt[2005],path;
long long qck(long long x,long long y=mod-2)
{
    long long res=1;
    while(y)
    {
        if(y&1) res*=x,res%=mod;
        y>>=1;x*=x,x%=mod;
    }
    return res;
}
void cal(int x,int f)
{
    d[x]=d[f]+1;
    g[x].push_back(x);
    for(auto y:e[x])
    {
        if(y==f) continue;
        cal(y,x);
        for(auto z:g[y])
        {
            for(auto w:g[x])
                dis[w][z]=dis[z][w]=d[w]+d[z]-d[x]*2;
        }
        for(auto z:g[y]) g[x].push_back(z);
        g[y].clear();
    }
}
void dfs(int x,int f)
{
    d[x]=d[f]+1;
    for(auto y:e[x])
    {
        if(y==f) continue;
        dfs(y,x);
    }
}
void solve(int x,int f,int c,int cnt)
{
    if((a[x]>a[c]||a[x]==a[c]&&x>=c)&&a[x]-a[c]==d[x]-d[c]) 
    {
        ans+=_2[cnt],ans%=mod;
        if(x!=c) ++cnt;
    }
    for(auto y:e[x])
    {
        if(y==f) continue;
        solve(y,x,c,cnt);
    }
    
}
void fun(int x,int f,int c)
{
    path.push_back(x);
    if(path.size()>=-k/2) nxt[path[path.size()+k/2]].push_back(x);
    dp[x][0]=dp[x][1]=dp[x][2]=0;
    if(x==c||(a[x]>a[c]||a[x]==a[c]&&x>c)&&a[x]-a[c]==d[x]-d[c]+k) ++dp[x][1];
    for(auto y:nxt[x])
        if(x==c||(a[x]>a[c]||a[x]==a[c]&&x>c)&&a[y]-a[c]==d[y]-d[c]+k) ++dp[x][0];
    for(auto y:nxt[x])
        dp[x][2]+=dp[y][1],dp[x][2]%=mod;
    long long cnt=0,res=1;
    for(auto y:e[x])
    {
        if(y==f) continue;
        fun(y,x,c);
        cnt+=dp[y][0];res*=dp[y][0]+1,res%=mod;
        dp[x][1]+=dp[y][1],dp[x][1]%=mod;
        if(dp[y][0]) dp[x][1]-=dp[y][0],dp[x][1]%=mod;
    }
    for(auto y:e[x])
    {
        if(y==f) continue;
        if(cnt-dp[y][0])
            dp[x][1]+=(res*qck(dp[y][0]+1)-1)%mod*(dp[y][2]-dp[y][0])%mod,dp[x][1]%=mod;
    }
    //cout<<c<<' '<<x<<':'<<'\n';
    //for(auto y:nxt[x]) cout<<y<<'\n';
    if(cnt) dp[x][1]+=_2[cnt]-1;
    //if(path.size()>=-k/2) nxt[path[path.size()+k/2]].push_back(x);
    path.pop_back();nxt[x].clear();
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    _2[0]=1;
    for(int i=1;i<=2000;++i) _2[i]=_2[i-1]*2%mod;
    cin>>t;  
    while(t--)
    {
        cin>>n>>k;ans=0;
        for(int i=1;i<=n;++i) e[i].clear(),g[i].clear();
        for(int i=1;i<n;++i)
        {
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        for(int i=1;i<=n;++i) cin>>a[i];
        cal(1,0);
        if(k>0||(k&1))
        {
            for(int i=1;i<=n;++i)
                for(int j=i+1;j<=n;++j)
                    if(abs(a[i]-a[j])==dis[i][j]+k) ++ans;
            cout<<ans+n<<'\n';
            continue;
        }
        if(!k)
        {
            for(int i=1;i<=n;++i) 
                dfs(i,0),solve(i,0,i,0);
            cout<<ans<<'\n';
            continue;
        }
        for(int i=1;i<=n;++i)
        {
            dfs(i,0);fun(i,0,i);
            ans+=dp[i][1],ans%=mod;
        }
        cout<<(ans+mod)%mod<<'\n';
    }
    return 0;
}