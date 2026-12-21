#include<bits/stdc++.h>
#include<bits/extc++.h>
#define ll long long
using namespace std;
using namespace __gnu_pbds;
const int N=1.5e5+10,M=1.5e7+10;
const int mod=998244853,base=1331;
string s[N];
vector<int> h[N];
int Pow[M];
ll f(int id,int l,int r){return (h[id][r]-(ll)h[id][l-1]*Pow[r-l+1]%mod+mod)%mod;}
int n,len=1e9,Max=0;
namespace Graph
{
    const int N=3e5+10;
    pair<int,int> e[2*N];
    int a[N],b[N],c[N];
    int dfn[N],low[N],cnt,tot;
    void clear()
    {
        cnt=tot=0;
        for(int i=0;i<=2*n;i++) dfn[i]=low[i]=0;
        for(int i=1;i<=2*n;i++) a[i]=b[i]=c[i]=0;
    }
    bool ok;
    void tarjan(int x)
    {
        if(!ok) return ;
        dfn[x]=low[x]=++cnt;
        for(int i=c[x];i>c[x-1];i--)
        {
            int to=a[i];
            if(!dfn[to]) tarjan(to),low[x]=min(low[x],low[to]);
            else low[x]=min(low[x],dfn[to]);
        }
        if(dfn[x]==low[x]&&x!=1) ok=0;
    }
    bool main()
    {
        for(int i=1;i<=2*n;i++)
        {
            if(e[i].first==-1) continue;
            b[e[i].first]++;
        }
        for(int i=1;i<=2*n;i++) b[i]+=b[i-1],c[i]=b[i];
        for(int i=1;i<=2*n;i++)
        {
            if(e[i].first==-1) continue;
            a[b[e[i].first]--]=e[i].second;
        }
        ok=1,tarjan(1);
        return ok&&cnt==n+tot;
    }
}
bool check(int len)
{
    gp_hash_table<ll,int> mp;
    Graph::clear();
    for(int i=1;i<=n;i++)
    {
        ll h=f(i,1,len);
        if(!mp[h]) mp[h]=n+(++Graph::tot);
        Graph::e[i]={mp[h],i};
    }
    for(int i=1;i<=n;i++)
    {
        ll h=f(i,s[i].size()-len+1,s[i].size());
        auto it=mp.find(h);
        if(it!=mp.end()) Graph::e[i+n]={i,it->second};
        else Graph::e[i+n]={-1,-1};
    }
    return Graph::main();
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) 
    {
        cin>>s[i];
        len=min(len,(int)s[i].size());
        Max=max(Max,(int)s[i].size());
        h[i].resize(s[i].size()+1);
        for(int j=0;j<s[i].size();j++)
            h[i][j+1]=((ll)h[i][j]*base+s[i][j])%mod;
    }
    Pow[0]=1;
    for(int i=1;i<=Max;i++) Pow[i]=(ll)Pow[i-1]*base%mod;
    while(len&&!check(len)) len--;
    cout<<len<<'\n';
    return 0;
}