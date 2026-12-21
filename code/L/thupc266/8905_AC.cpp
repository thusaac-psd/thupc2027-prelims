#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> PII;
const int N=4e3+10,M=2e3,mod=1e9+7;
int s[N],c[N],a[N];
int n,k,h,rt;
vector<int> edge[N];
int dfs(int u,int fa,int d)
{
    s[d+M]=u,c[u]=0;
    int x=1,y=0;
    if(PII(a[u],u)>PII(a[rt],rt)&&a[u]-a[rt]==d+k)
    {
        if(h<0) y=1;
        else if(!h) x=2;
        else c[s[d-h+1+M]]++;
    }
    for(int v:edge[u])
    {
        if(v==fa) continue;
        int f=dfs(v,u,d+1);
        y=(y*(c[v]+1)+x*f)%mod,x=x*(c[v]+1)%mod;
    }
    return (x+y-1+mod)%mod;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
            edge[i].clear();
        for(int i=1;i<n;i++)
        {
        	int u,v;
            cin>>u>>v;
            edge[u].push_back(v),edge[v].push_back(u);
        }
        for(int i=1;i<=n;i++)
            cin>>a[i];
        if(k>0||k%2) h=-1;
        else h=-k/2;
        int ans=n;
        for(rt=1;rt<=n;rt++)
            ans=(ans+dfs(rt,0,0))%mod;
        cout<<ans<<'\n';
    }
    return 0;
}
