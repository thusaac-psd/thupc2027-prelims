#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll N=2e3+3,H=1e9+7;
ll n,m,K,rt,ans,a[N],num[N],dep[N],pw[N];
bool ban[N],ok[N];
vector<int>ve[N];
deque<ll>f[N];
void Dfs(int x,int fa)
{
    dep[x]=dep[fa]+1;
    if(!ban[x]&&a[rt]-a[x]==dep[x]-dep[rt]+K)ok[x]=1;
    for(int y:ve[x])if(y!=fa)Dfs(y,x);
}
void Add(ll &x,ll y){x=(x+y)%H;}
void New(int x,int fa,int v)
{
    if(x!=rt&&ok[x])ans=(ans+pw[v])%H,v++;
    for(int y:ve[x])if(y!=fa)New(y,x,v);
}
int val[N],hson[N];
void Pre(int x,int fa)
{
    val[x]=1;hson[x]=0;
    for(int y:ve[x])if(y!=fa)
    {
        Pre(y,x);
        if(val[y]+1>val[x])val[x]=val[y]+1,hson[x]=y;
    }
}
void Ans(int x,int fa)
{
    if(!hson[x]){f[x].push_back(ok[x]);return;}
    Ans(hson[x],x);
    ll s0=1,s1=0,s2=0,sx=(int)f[hson[x]].size()+1,sy=sx-1;
    f[x].resize(sx,0);
    ll v1=m-1<sy?f[hson[x]][m-1]:0,v2=m<sy?f[hson[x]][m]:0,v3=m+1<sy?f[hson[x]][m+1]:0;
    s2=(s2*(v1+1)+s1*v1+(s0-1+H)*(v2+v3))%H;
    s0=s0*(v1+1)%H;s1=(s1+v2+v3)%H;
    f[x].swap(f[hson[x]]);f[x].push_front(ok[x]);
    if(m<sx)f[x][m]=0;
    if(m+1<sx)f[x][m+1]=(v2+v3)%H;
    for(int y:ve[x])if(y!=fa)
    {
        if(y==hson[x])continue;
        Ans(y,x);
        sy=(int)f[y].size();
        v1=m-1<sy?f[y][m-1]:0,v2=m<sy?f[y][m]:0,v3=m+1<sy?f[y][m+1]:0;
        s2=(s2*(v1+1)+s1*v1+(s0-1+H)*(v2+v3))%H;
        s0=s0*(v1+1)%H;s1=(s1+v2+v3)%H;
        for(int i=0;i<min(m,sy);i++)Add(f[x][i+1],f[y][i]);
        if(m+1<sx)Add(f[x][m+1],v2+v3);
    }
    if(m<sx)f[x][m]=(s0+s2-1+H)%H;
}
void Sol()
{
    for(int i=1;i<=n;i++)ok[i]=0;
    Dfs(rt,0);m=(-K/2);
    if(K>0||K%2!=0||m>=n){ans=(ans+count(ok+1,ok+n+1,1)+1)%H;return;}
    if(K==0){New(rt,0,0);ans=(ans+1)%H;return;}
    for(int i=1;i<=n;i++)f[i].clear();
    Pre(rt,0);Ans(rt,0);
    for(int i=0;i<min((ll)f[rt].size(),m+2);i++)ans=(ans+f[rt][i])%H;
    ans=(ans+1)%H;
}
void Solve()
{
    cin>>n>>K;ans=0;
    for(int i=1;i<=n;i++)ve[i].clear(),num[i]=i;
    for(int i=1,x,y;i<n;i++)cin>>x>>y,ve[x].push_back(y),ve[y].push_back(x);
    for(int i=1;i<=n;i++)cin>>a[i],ban[i]=0;
    sort(num+1,num+n+1,[&](int X,int Y){return a[X]>a[Y];});
    for(int i=1;i<=n;i++)rt=num[i],Sol(),ban[rt]=1;
    cout<<ans<<endl;
}
int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int _;cin>>_;pw[0]=1;
    for(int i=1;i<N;i++)pw[i]=pw[i-1]*2%H;
    while(_--)Solve();
    return 0;
}