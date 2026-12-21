#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+10;
int a[N],m1[N],m2[N];
vector<int> edge[N];
void ins(int u,int x)
{
    if(x>m1[u]) m2[u]=m1[u],m1[u]=x;
    else m2[u]=max(m2[u],x);
}
void dfs(int u,int fa)
{
    for(int v:edge[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        int d=a[v]-a[u],l=min(0ll,d),r=max(0ll,d);
        ins(u,m1[v]-l),ins(u,m2[v]-r);
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)
            cin>>a[i],m1[i]=m2[i]=max(0ll,a[i]);
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            edge[u].push_back(v),edge[v].push_back(u);
        }
        dfs(1,0);
        cout<<m1[1]+m2[1]-a[1]<<'\n';
        for(int i=1;i<=n;i++)
            edge[i].clear();
    }    
    return 0;
}