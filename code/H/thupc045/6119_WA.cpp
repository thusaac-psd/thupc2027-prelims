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
    a[u]-=a[f];
}
long long xx[N],yy[N];
long long ans=0;
void calc(int u,int f)
{
    if(a[u]>0)xx[u]=a[u],yy[u]=0;
    else xx[u]=0,yy[u]=abs(a[u]);
    long long mxa=0,mxb=0;
    for(auto v:g[u])
    {
        if(v==f)continue;
        calc(v,u);
        mxa=max(mxa,yy[v]);
        mxb=max(mxb,xx[v]);
    }
    long long aa=0,bb=0;
    bool tga=0,tgb=0;
    for(auto v:g[u])
    {
        if(v==f)continue;
        if(mxa==yy[v]&&tga==0)
        {
            tga=1;
        }
        else aa=max(aa,yy[v]);
        if(mxb==xx[v]&&tgb==0)
        {
            tgb=1;
        }
        else bb=max(bb,xx[v]);
    }
    aa=max(aa,min(mxa,xx[u]));
    bb=max(bb,min(mxb,yy[u]));
    if(u!=1)
    {
        aa=min(aa,xx[u]);
        bb=min(bb,yy[u]);
    }
    long long val=max(0ll,max(aa-xx[u],bb-yy[u]));
    
    xx[u]+=val;yy[u]+=val;
    ans+=xx[u]+yy[u];
    
    xx[u]-=aa;
    yy[u]-=bb;
    for(auto v:g[u])
    {
        if(v==f)continue;
        
        if(xx[v]<=bb)
        {
            ans-=xx[v];
        }
        else
        {
            ans-=bb;
            xx[u]+=xx[v]-bb;
        }
        if(yy[v]<=aa)
        {
            ans-=yy[v];
        }
        else 
        {
            ans-=aa;
            yy[u]+=yy[v]-aa;
        }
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
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);


        ans=0;
        calc(1,0);
        cout<<ans<<'\n';
    }
}