#include<bits/stdc++.h>
#include<bits/extc++.h>
#define ll long long
using namespace std;
using namespace __gnu_pbds;
const int N=1.5e5+10,M=1.5e7+N+10;
const ll mod=3+(ll)1e18,base=1331;
string s[N];
int p[N];
ll Pow[M];
vector<ll> ft[N],bk[N];
int n;
struct Grah
{
    struct node{int to,nxt;}e[2*M];
    int head[M],cnt;
    int tot;
    bool book[M];
    void dfs(int x)
    {
        if(book[x]) return ;
        tot+=x<=n,book[x]=1;
        for(int i=head[x];i;i=e[i].nxt) dfs(e[i].to);
        head[x]=0;
    }
    void link(int x,int y)
    {
        if(book[x]) dfs(y);
        else 
        {
            e[++cnt]={y,head[x]};
            head[x]=cnt;
        }
    }
    void init(){book[1]=1,tot=1;}
}A,B;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i],p[i]=i;
    Pow[0]=1;
    for(int i=1;i<=1.5e7;i++) Pow[i]=(__int128_t)Pow[i-1]*base%mod;
    for(int i=1;i<=n;i++)
    {
        int m=s[i].size();
        ft[i].resize(m+1),bk[i].resize(m+1);
        for(int j=1;j<=m;j++) ft[i][j]=((__int128_t)ft[i][j-1]*base+s[i][j-1])%mod;
        for(int j=1;j<=m;j++) bk[i][j]=(bk[i][j-1]+(__int128_t)Pow[j-1]*s[i][m-j])%mod;
    }
    sort(p+1,p+1+n,[&](int x,int y){return s[x].size()>s[y].size();});
    int dot=n;
    A.init(),B.init();
    for(int d=s[p[1]].size();d;d--)
    {
        gp_hash_table<ll,int> mp;
        for(int i=1;i<=n&&s[p[i]].size()>=d;i++)
        {
            if(!mp[ft[p[i]][d]]) mp[ft[p[i]][d]]=++dot;
            A.link(mp[ft[p[i]][d]],p[i]);
            B.link(p[i],mp[ft[p[i]][d]]);
        }
        for(int i=1;i<=n&&s[p[i]].size()>=d;i++)
        {
            auto it=mp.find(bk[p[i]][d]);
            if(it!=mp.end())
            {
                A.link(p[i],it->second);
                B.link(it->second,p[i]);
            }
        }
        if(A.tot==n&&B.tot==n)
        {
            cout<<d<<'\n';
            return 0;
        }
    }
    cout<<0<<'\n';
    return 0;
}