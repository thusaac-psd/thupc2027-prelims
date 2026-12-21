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
    int hh=1, tt=0; // bfs
    ord[++tt]=1; // topo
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
        int sum1=0, max1=0, sum2=0, max2=0, cnt1=0, cnt2=0;
        for(int v:e[u])
        {
            if(v==fa[u])continue;
            if(dp1[v]>0)
            {
                max1=max(max1, dp1[v]);
                cnt1++;
            }
            if(dp2[v]>0)
            {
                max2=max(max2, dp2[v]);
                cnt2++;
            }
        }
        if(a[u]>0)
        {
            for(int v:e[u])
            {
                if(v==fa[u])continue;
                if(dp1[v]>0)sum1+=min(a[u], dp1[v]);
            }
            ans-=sum1;
            dp1[u]=max(0ll, a[u]-max1);
            dp2[u]=0;
        }
        else if(a[u]<0)
        {
            for(int v:e[u])
            {
                if(v==fa[u])continue;
                if(dp2[v]>0)sum2+=min(-a[u], dp2[v]);
            }
            ans-=sum2;
            dp2[u]=max(0ll, -a[u]-max2);
            dp1[u]=0;
        }else{
            if(cnt1>1&&cnt2>1)
            {
                if(cnt1>cnt2)
                {
                    ans-=cnt1-2;
                    dp1[u]=max1-1;
                    dp2[u]=max(0ll, max2-1);
                }else if(cnt1<cnt2){
                    ans-=cnt2-2;
                    dp1[u]=max(0ll, max1-1);
                    dp2[u]=max2-1;
                }else{
                	ans-=cnt1-2;
                	dp1[u]=max(0ll,max1-1);
                	dp2[u]=max(0ll,max2-1);
				}
            }
            else if(cnt1>1)
            {
                ans-=cnt1-2;
                dp1[u]=max1-1;
                dp2[u]=max(0ll, max2-1);
            }else if(cnt2>1)
            {
                ans-=cnt2-2;
                dp1[u]=max(0ll, max1-1);
                dp2[u]=max2-1;
            }else{
                dp1[u]=max1;
                dp2[u]=max2;
            }
        }
        //cout<<"u: "<<max(dp1[u], dp2[u])<<'\n';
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