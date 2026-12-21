#include <bits/stdc++.h>
using namespace std;
const int N=2000005;
vector<int> g[N];
int fa[N];
long long a[N],b1[N],b2[N];
void dfs(int u,int p)
{
    fa[u]=p;
    long long P=0,S=0;
    if(a[u]<0) P=-a[u];
    if(a[u]>0) S=a[u];
    for(int v:g[u])
    {
        if(v==p) continue;
        dfs(v,u);
        long long Pv=0,Sv=0;
        if(a[v]<0) Pv=-a[v];
        if(a[v]>0) Sv=a[v];
        long long A=P-Pv,B=S-Sv;
        long long q1=0,q2=0;
        if(b1[v]>0) q1=b1[v];
        if(b2[v]>0) q2=b2[v];
        long long r1=q2-max(A,B),r2=q1-min(A,B);
        if(r1>b1[u])
        {
            b2[u]=b1[u];
            b1[u]=r1;
        }
        else if(r1>b2[u]) b2[u]=r1;
        if(r2>b1[u])
        {
            b2[u]=b1[u];
            b1[u]=r2;
        }
        else if(r2>b2[u]) b2[u]=r2;
    }
}
int main()
{
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            g[i].clear();
            cin>>a[i];
            b1[i]=b2[i]=-1e18;
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        long long ans=abs(a[1]);
        if(b1[1]>0) ans+=b1[1];
        if(b2[1]>0) ans+=b2[1];
        cout<<ans<<'\n';
    }
    return 0;
}