#include<bits/stdc++.h>
#define pl pair<long long int,long long int>
using namespace std;
constexpr long long int mod=998244353;
mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
long long int t,n,a[2000005],u,v,dp[2000005],pos[2000005],neg[2000005],d[2000005];
vector<long long> e[2000005];
void dfs(int x,int f)
{
    dp[x]=pos[x]=neg[x]=d[x]=0;
    if(a[x]>=0) dp[x]=pos[x]=a[x];
    else dp[x]=neg[x]=-a[x];
    long long mx1=0,mx2=0;
    for(auto y:e[x])
    {
        if(y==f) continue;
        dfs(y,x);
        if(mx1<pos[y]-pos[x]) mx2=mx1,mx1=pos[y]-pos[x];
        else if(mx2<pos[y]-pos[x]) mx2=pos[y]-pos[x];
        if(mx1<neg[y]-neg[x]) mx2=mx1,mx1=neg[y]-neg[x];
        else if(mx2<neg[y]-neg[x]) mx2=neg[y]-neg[x];
    }
    dp[x]+=mx2*2,pos[x]+=mx2,neg[x]+=mx2;
    //if(x==1) cout<<x<<' '<<dp[x]<<' '<<pos[x]<<' '<<neg[x]<<'\n';
    vector<long long> s;
    for(auto y:e[x])
    {
        if(y==f) continue;
        dp[x]+=dp[y];
        long long w=0;
        if(pos[y]<=pos[x]) dp[x]-=pos[y];
        else dp[x]-=pos[x];
        if(neg[y]<=neg[x]) dp[x]-=neg[y];
        else dp[x]-=neg[x];
        w=max(pos[y]-pos[x],neg[y]-neg[x]);
        if(w<0) dp[x]-=min(-w,d[y]);
        if(w+d[y]>0) s.push_back(w+d[y]);
    }
    sort(s.begin(),s.end());
    reverse(s.begin(),s.end());
    if(s.size()>1)
    {
        s[0]-=s[1];
        dp[x]+=s[1],pos[x]+=s[1],neg[x]+=s[1];
        for(int i=1;i<s.size();++i) dp[x]-=s[i];
    }
    if(s.size()) d[x]=s[0];
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;  
    while(t--)
    {
        cin>>n;
        for(int i=1;i<=n;++i) e[i].clear();
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<n;++i)
        {
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        cout<<dp[1]<<'\n';
        //for(int i=1;i<=n;++i) cout<<dp[i]<<' '<<pos[i]<<' '<<neg[i]<<' '<<d[i]<<'\n';
    }
    return 0;
}