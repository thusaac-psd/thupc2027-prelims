#include<bits/stdc++.h>
#define ll long long
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rof(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int Maxn=2e3,Mod=1e9+7;

int n,K,ans,a[Maxn+5],pw[Maxn+5],b[Maxn+5];
int mp[Maxn+5][Maxn+5],my[Maxn+5][Maxn+5];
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
vector<int> vx,wx,wy;
inline void dfs1(int x,int f,int d)
{
    if(d==(-K)/2) vx.push_back(b[x]);
    if(d>(-K)/2)
    {
        int a1=d-(-K)/2;
        if(mp[x][a1]) wx.push_back(mp[x][a1]);
        if(my[x][a1]) wy.push_back(my[x][a1]);
    }
    for(auto y:v[x]) if(y!=f) dfs1(y,x,d+1);
}
inline void dfs2(int x,int f,int d,int rt)
{
    if(x>rt && abs(a[x]-a[rt])==d+K) ans=(ans+1)%Mod;
    for(auto y:v[x]) if(y!=f) dfs2(y,x,d+1,rt);
}
inline void Work1()
{
    if(K<0 && K%2==0)
    {
        int m=0;
        For(i,1,n)
        {
            b[i]=-1;
            For(j,1,i-1) if(a[i]==a[j]) {b[i]=b[j]; break;}
            if(b[i]==-1) b[i]=++m;
        }
        For(i,1,n) For(j,1,n) mp[i][j]=my[i][j]=0;
        For(i,1,n) For(j,1,n) if(a[j]>a[i] && a[j]-a[i]<=n)
            mp[i][a[j]-a[i]]=b[j],my[j][a[j]-a[i]]=b[i];
        For(rt,1,n)
        {
            static int f[Maxn+5][4][2][2]; 
            static int cnt[Maxn+5],dx[Maxn+5],dy[Maxn+5];
            For(i,1,m)
            {
                cnt[i]=dx[i]=dy[i]=0;
                For(j,0,3) For(k,0,1) For(l,0,1) f[i][j][k][l]=0;
            }
            For(i,1,m) f[i][0][0][0]=1;
            for(auto y:v[rt])
            {
                vector<int>().swap(vx);
                vector<int>().swap(wx);
                vector<int>().swap(wy);
                dfs1(y,rt,1);
                for(auto i:vx) cnt[i]++;
                for(auto i:wx) dx[i]++;
                for(auto i:wy) dy[i]++;
                For(i,1,m) if(cnt[i] || dx[i] || dy[i])
                {
                    // cerr<<rt<<' '<<i<<' '<<y<<' '<<cnt[i]<<' '<<dx[i]<<' '<<dy[i]<<endl;
                    static int g[4][2][2];
                    For(j,0,3) For(k,0,1) For(l,0,1) g[j][k][l]=f[i][j][k][l];
                    if(cnt[i]) {Rof(j,3,0) For(k,0,1) For(l,0,1) g[min(3,j+1)][k][l]=(g[min(3,j+1)][k][l]+1ll*f[i][j][k][l]*cnt[i])%Mod;}
                    if(dx[i]) {For(j,0,3) For(l,0,1) g[min(3,j+1)][1][l]=(g[min(3,j+1)][1][l]+1ll*f[i][j][0][l]*dx[i])%Mod;}
                    if(dy[i]) {For(j,0,3) For(l,0,1) g[min(3,j+1)][l][1]=(g[min(3,j+1)][l][1]+1ll*f[i][j][l][0]*dy[i])%Mod;}
                    For(j,0,3) For(k,0,1) For(l,0,1) f[i][j][k][l]=g[j][k][l];
                    cnt[i]=dx[i]=dy[i]=0;
                }
            }
            For(i,1,m) For(k,0,1) For(l,0,1) if(f[i][3][k][l]) ans=(ans+f[i][3][k][l])%Mod;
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