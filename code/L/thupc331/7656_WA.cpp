#include<bits/stdc++.h>
#define ll long long
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rof(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int Maxn=2e3,Mod=1e9+7;

int n,K,ans,a[Maxn+5],pw[Maxn+5],b[Maxn+5];
vector<int> v[Maxn+5];

inline void dfs(int x,int f,int d,int cnt,int rt)
{
    if(a[x]>=a[rt] && d==a[x]-a[rt])
    {
        cnt++;
        if(x==rt) ans=(ans+1)%Mod;
        else ans=(ans+pw[cnt-2])%Mod;
    }
    for(auto y:v[x]) if(y!=f) dfs(y,x,d+1,cnt,rt);
}
inline void Work0() {For(i,1,n) dfs(i,0,0,0,i);}
vector<int> vx;
inline void dfs1(int x,int f,int d)
{
    if(d==(-K)/2) vx.push_back(b[x]);
    for(auto y:v[x]) if(y!=f) dfs1(y,x,d+1);
}
inline void dfs2(int x,int f,int d,int rt)
{
    if(x>rt && abs(a[x]-a[rt])==d+K) ans=(ans+1)%Mod;
    for(auto y:v[x]) if(y!=f) dfs2(y,x,d+1,rt);
}
inline void Work1()
{
    if(K%2==0)
    {
        int m=0;
        For(i,1,n)
        {
            b[i]=-1;
            For(j,1,i-1) if(a[i]==a[j]) {b[i]=b[j]; break;}
            if(b[i]==-1) b[i]=++m;
        }
        For(rt,1,n)
        {
            static int f[Maxn+5][4]; memset(f,0,sizeof(f));
            For(i,1,m) f[i][0]=1;
            for(auto y:v[rt])
            {
                static int cnt[Maxn+5];
                vector<int>().swap(vx),dfs1(y,rt,1);
                for(auto i:vx) cnt[i]++;
                for(auto i:vx) if(cnt[i])
                {
                    Rof(j,3,0) f[i][min(3,j+1)]=(f[i][min(3,j+1)]+1ll*f[i][j]*cnt[i])%Mod;
                    cnt[i]=0;
                }
            }
            For(i,1,m) if(f[i][3]) ans=(ans+f[i][3])%Mod;
        }
    }
    For(rt,1,n) dfs2(rt,0,0,rt);
    ans=(ans+n)%Mod;
}
inline void Solve()
{
    cin>>n>>K; ans=0;
    For(i,1,n-1)
    {
        int a,b; cin>>a>>b;
        v[a].push_back(b),v[b].push_back(a);
    }
    For(i,1,n) cin>>a[i];
    if(K==0) Work0();
    else Work1();
    cout<<ans<<'\n';
    For(i,1,n) vector<int>().swap(v[i]);
}

int main()
{
    // freopen("1.in","r",stdin);

    pw[0]=1; For(i,1,Maxn) pw[i]=pw[i-1]*2%Mod;
    int T; cin>>T;
    while(T--) Solve();
    return 0;
}