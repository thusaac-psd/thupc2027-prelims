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
    long long mx=0,my=0;
    int cx=0,cy=0;
    for(int v:g[u])
    {
        if(v==p) continue;
        dfs(v,u);
        if(x[v]>mx)
        {
            mx=x[v];
            cx=1;
        }
        else if(x[v]==mx) cx++;
        if(y[v]>my)
        {
            my=y[v];
            cy=1;
        }
        else if(y[v]==my) cy++;
    }
    long long dx=0,dy=0;
    if(mx>P) dx=mx-P;
    if(my>S) dy=my-S;
    long long d;
    if(cx>=2||cy>=2)
    {
        d=dx>dy?dx:dy;
    }
    else
    {
        d=dx<dy?dx:dy;
    }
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
        long long ans=x[1]+y[1];
        for(int i=2; i<=n; i++)
        {
            int v=fa[i];
            if(x[i]>x[v]) ans+=x[i]-x[v];
            if(y[i]>y[v]) ans+=y[i]-y[v];
        }
        cout<<ans<<'\n';
    }
    return 0;
}