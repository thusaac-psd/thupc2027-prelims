#include<bits/stdc++.h>
#include<bits/extc++.h>
#define ll long long
using namespace std;
using namespace __gnu_pbds;
const int N=1.5e5+10,M=1.5e7+10;
const int mod=999999937,base=20100529;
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
    bool vis1[N],vis2[N];
    int lst,tot;
    void clear()
    {
        tot=0;
        for(int i=1;i<=2*n;i++) a[i]=b[i]=c[i]=vis1[i]=vis2[i]=0;
    }
    void dfs(int x)
    {
        vis1[x]=1,lst=x;
        for(int i=c[x];i>c[x-1];i--)
        {
            int to=a[i];
            if(!vis1[to]) dfs(to);
        }
    }
    void dfs2(int x)
    {
        vis2[x]=1;
        for(int i=c[x];i>c[x-1];i--)
        {
            int to=a[i];
            if(!vis2[to]) dfs2(to);
        }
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
        dfs(1),dfs2(lst);
        for(int i=1;i<=n+tot;i++) if(!vis2[i]) return 0;
        return 1;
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