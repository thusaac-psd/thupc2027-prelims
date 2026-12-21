#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<vector>
#include<map>
#include<set>
#include<queue>
using namespace std;
typedef long long ll;
typedef long double ld;
#define int long long
const int N=2100,MOD=1e9+7;
int n,a[N],k,path[N],cnt[N];
vector<int>e[N];
int dfs(int x,int fa,int de,int rt)
{
    path[de]=x;
    bool check=((a[x]>a[rt])||(a[x]==a[rt]&&x>rt))&&(de==(a[x]-a[rt]-k));
    if(k%2!=0||k>0)
    {
        int res=check;
        for(int i=0;i<e[x].size();i++)
        {
            int y=e[x][i];
            if(y==fa) continue;
            res=(0ll+res+dfs(y,x,de+1,rt))%MOD;
        }
        return res;
    }
    if(check&&k<0) cnt[path[de+k/2+1]]++;
    int res1=0,res2=1;
    for(int i=0;i<e[x].size();i++)
    {
        int y=e[x][i];
        if(y==fa) continue;
        int res=dfs(y,x,de+1,rt);
        res1=(0ll+1ll*res1*(cnt[y]+1)+1ll*res2*(res-1+MOD)%MOD)%MOD;
        res2=1ll*res2*(cnt[y]+1)%MOD;
    }
    int res=(0ll+res1+res2)%MOD;
    if(check&&k==0) res=2ll*res%MOD;
    return res;
}
signed main()
{
    int T;scanf("%lld",&T);
    while(T--)
    {
        scanf("%lld%lld",&n,&k);
        for(int i=1;i<=n;i++) e[i].clear();
        for(int i=1;i<=(n-1);i++)
        {
            int u,v;scanf("%lld%lld",&u,&v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
        int ans=n;
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=n;j++) path[j]=cnt[j]=0;
            int res=dfs(i,0,0,i);
            if(k>0||k%2!=0) ans=(0ll+ans+res)%MOD;
            else ans=(0ll+ans+res-1+MOD)%MOD;
        }
        printf("%lld\n",ans);
    }
    return 0;
}