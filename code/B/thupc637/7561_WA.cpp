#include<bits/stdc++.h>
#include<bits/extc++.h>
#define ll long long
using namespace std;
using namespace __gnu_pbds;
const int N=1.5e5+10,M=1.5e7+10;
const int mod=999999937,mod2=998244853,base=20100529;
string s[N];
vector<pair<int,int> > ft[N],bk[N];
int Pow[M],Pow2[M];
int n,len=1e9;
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
ll f(pair<int,int> x)
{
    return x.first*20100529ll+x.second;
}
bool check(int len)
{
    gp_hash_table<ll,int> mp;
    Graph::clear();
    for(int i=1;i<=n;i++)
    {
        ll h=f(ft[i][len]);
        if(!mp[h]) mp[h]=n+(++Graph::tot);
        Graph::e[i]={mp[h],i};
    }
    for(int i=1;i<=n;i++)
    {
        ll h=f(bk[i][len]);
        auto it=mp.find(h);
        if(it!=mp.end()) Graph::e[i+n]={i,it->second};
        else Graph::e[i+n]={-1,-1};
    }
    return Graph::main();
}
int w[26];
int main()
{
    mt19937 rd(time(0));
    for(int c=0;c<26;c++) w[c]=rd()&65535;
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) 
    {
        cin>>s[i];int m=s[i].size();
        len=min(len,m);
    }
    Pow[0]=Pow2[0]=1;
    for(int i=1;i<=len;i++) 
    {
        Pow[i]=(ll)Pow[i-1]*base%mod;
        Pow2[i]=(ll)Pow2[i-1]*base%mod;
    }
    for(int i=1;i<=n;i++)
    {
        int m=s[i].size();
        ft[i].resize(m+1),bk[i].resize(m+1);
        for(int j=1;j<=m;j++)
        {
            ft[i][j].first=((ll)ft[i][j-1].first*base+w[s[i][j-1]-'a'])%mod;
            ft[i][j].second=((ll)ft[i][j-1].second*base+w[s[i][j-1]-'a'])%mod2;
            int c=s[i][m-j]-'a';
            bk[i][j].first=(bk[i][j-1].first+(ll)w[c]*Pow[j-1])%mod;
            bk[i][j].second=(bk[i][j-1].second+(ll)w[c]*Pow2[j-1])%mod2;
        }   
    }
    while(len&&!check(len)) len--;
    cout<<len<<'\n';
    return 0;
}