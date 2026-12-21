#include<bits/stdc++.h>
using namespace std;

#define int long long

const int maxn=2e6+5;

vector<int> e[maxn];
int a[maxn], ord[maxn], fa[maxn], dp1[maxn], dp2[maxn], ans;
void solve()
{
    int n;
    cin>>n;
    ans=0;
    for(int i=1; i<=n; i++)
    {
        cin>>a[i];
        ans+=abs(a[i]);
        e[i].clear();
        dp1[i]=0;dp2[i]=0;
    }
    for(int i=1; i<n; i++)
    {
        int u, v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int hh=1, tt=0;
    ord[++tt]=1;
    fa[1]=0;
    while(hh<=tt)
    {
        int u=ord[hh++];
        for(int v:e[u])
        {
            if(v==fa[u])continue;
            fa[v]=u;
            ord[++tt]=v;
        }
    }
    for(int i=n; i>=1; i--)
    {
        int u=ord[i];
        int sum1=0, max1=0, sum2=0, max2=0;
        for(int v:e[u])
        {
            if(v==fa[u])continue;
            sum1+=dp1[v];
            max1=max(max1, dp1[v]);
            sum2+=dp2[v];
            max2=max(max2, dp2[v]);
        }
        
        if(a[u]<=0)
        {
            ans-=sum1-max1;
        }
        if(a[u]>=0)
        {
            ans-=sum2-max2;
        }
        
        int val=a[u]+max1-max2;
        
        if(val>0)
        {
            dp1[u]=0;
            dp2[u]=val;
        }else{
            dp1[u]=-val;
            dp2[u]=0;
        }
    }
    if(a[1]==0)
    {
        ans+=dp1[1]+dp2[1];
    }
    cout<<ans<<'\n';
}

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;
    cin>>t;
    while(t--)
    {
        solve();
    }
    return 0;
}