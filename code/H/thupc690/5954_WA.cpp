#include <bits/stdc++.h>
using namespace std;
const int N=2000005;
vector<int> g[N];
int fa[N];
long long a[N],x[N],y[N];
void dfs(int u,int p)
{
    fa[u]=p;
    long long P=0,S=0;
    if(a[u]<0) P=-a[u];
    if(a[u]>0) S=a[u];
    long long b1=LLONG_MIN,b2=LLONG_MIN;
    for(int v:g[u])
    {
        if(v==p) continue;
        dfs(v,u);
        long long c1=x[v]-P,c2=y[v]-S;
        if(c1>b1)
        {
            b2=b1;
            b1=c1;
        }
        else if(c1>b2) b2=c1;
        if(c2>b1)
        {
            b2=b1;
            b1=c2;
        }
        else if(c2>b2) b2=c2;
    }
    long long d=(b2>0)?b2:0;
    x[u]=P+d;
    y[u]=S+d;
}
int main()
{
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        for(int i=1; i<=n; i++)
        {
            g[i].clear();
            cin>>a[i];
        }
        for(int i=1; i<n; i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        long long ans=0;
        for(int i=1; i<=n; i++) ans+=x[i]+y[i];
        for(int i=2; i<=n; i++)
        {
            int v=fa[i];
            ans-=min(x[i],x[v]);
            ans-=min(y[i],y[v]);
        }
        cout<<ans<<'\n';
    }
    return 0;
}