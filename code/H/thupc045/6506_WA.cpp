#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
int _;
int n;
int a[N];
vector<int>g[N];
void dfs(int u,int f)
{
    for(auto v:g[u])
    {
        if(v==f)continue;
        dfs(v,u);
    }
}
long long xx[N],yy[N];
long long ans=0;
void calc(int u,int f)
{
    if(a[u]>0)xx[u]=a[u],yy[u]=0;
    else xx[u]=0,yy[u]=-a[u];
    vector<long long>tp;
    for(auto v:g[u])
    {
        if(v==f)continue;
        calc(v,u);
        tp.push_back(max(0ll,xx[v]-xx[u]));
        tp.push_back(max(0ll,yy[v]-yy[u]));
    }
    sort(tp.begin(),tp.end(),greater<long long>());
    if(tp.size()>1)
    {
        ans+=tp[1]*2;
        xx[u]+=tp[1];
        yy[u]+=tp[1];
    }
    for(auto v:g[u])
    {
        if(v==f)continue;
        ans-=min(xx[u],xx[v]);
        ans-=min(yy[u],yy[v]);
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>_;
    while(_--)
    {
        
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            g[i].clear();
        }
        ans=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            ans+=abs(a[i]);
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        calc(1,0);
        cout<<ans<<'\n';
    }
}