#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <utility>
#include <cstring>
#include <iomanip>
#include <vector>
#include <bitset>
#include <string>
#include <stack>
#include <queue>
#include <cmath>
#include <list>
#include <map>
#include <set>

#define c1(x) __builtin_popcount(x)
#define Code ios::sync_with_stdio(0);
#define by cin.tie(0);
#define ChthollyTree__ cout.tie(0);
#define uint unsigned long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define per(i,l,r) for(int i=r;i>=l;i--)
#define lowbit(x) x&-x
#define int long long
#define i128 __int128
#define pb push_back
#define ri register
#define il inline
#define db double

using namespace std;

typedef pair<int,int> pii;
typedef pair<db,db> pdd;

template<class T>
void read(T &a,bool f=0,char ch=getchar())
{
    for(a=0;ch<'0'||ch>'9';ch=getchar()) ch=='-' ?f=1:0;
    for(;ch>='0'&&ch<='9';ch=getchar()) a=(a<<3)+(a<<1)+(ch-'0');
    a=f?-a:a;
}

template<class T,class... Y>
void read(T &t,Y &... a)
{
    read(t);read(a...);
}

const int N=2010,B=100,mod=1e9+7;
int n,k,pw[N],tot,res,deg[N],dep[N],id[N],f[N][12],a[N];
vector<int> g[N],ng[N];
bitset<N> bit[720];

void dfs(int u,int fa)
{
    f[u][0]=fa;
    dep[u]=dep[fa]+1;
    rep(i,1,11) f[u][i]=f[f[u][i-1]][i-1];
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs(v,u);
    }
}


int LCA(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    per(i,0,11) if(dep[f[u][i]]>=dep[v]) u=f[u][i];
    if(u==v) return u;
    per(i,0,11)
        if(f[u][i]!=f[v][i])
        {
            u=f[u][i];
            v=f[v][i];
        }
    return f[u][0];
}

int dis(int x,int y)
{
    return dep[x]+dep[y]-2*dep[LCA(x,y)];
}
int idd[N];
bool cmp(int i, int j) {return a[i] < a[j];}
int dfn[N], las[N], cntd = 0;
void dfs_(int u, int f) {
	dep[u] = dep[f] + 1; dfn[u] = ++cntd;
	for (int v : g[u]) {
		if (v == f) continue;
		dfs_(v, u);
	} las[u] = cntd;
}
int tr[N];
void upd(int i, int x) {for (; i < N; i += (i & -i)) tr[i] += x;}
int que(int i) {int ans = 0; for (; i; i -= (i & -i)) ans += tr[i]; return ans;}
void solve()
{
    tot=0;
    cin>>n>>k;
    rep(i,1,n)  g[i].clear(),deg[i]=0,id[i]=0,ng[i].clear();
    rep(i,1,n-1)
    {
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    rep(i,1,n) cin>>a[i];
    if(k==0)
    {
        /*res=n;
        for(int i=1;i<=n;i++) dfs(i,i,0,0,0);
        cout<<res<<"\n";*/
        res = n;
        for (int i = 1; i <= n; i++) idd[i] = i;
        sort(idd + 1, idd + n + 1, cmp);
        for (int i = 1; i <= n; i++) {
        	int s = idd[i];
        	cntd = 0; dfs_(s, 0);
        	memset(tr, 0, sizeof(tr));
        	for (int j = i + 1; j <= n; j++) {
        		int v = idd[j];
        		if (a[v] - a[s] != dep[v] - 1) {continue;}
        		(res += pw[que(dfn[v])]) %= mod;
        		upd(dfn[v], 1); upd(las[v] + 1, -1);
			}
		} cout << res << "\n";
        return;
    }
    dfs(1,0);
    int cnt=0;
    rep(i,1,n)
    {
        rep(j,i+1,n)
        {
            if(abs(a[i]-a[j])==dis(i,j)+k)
            {
                ng[i].pb(j);
                ng[j].pb(i);
                deg[i]++;deg[j]++;
                cnt++;
            }        
        }
    }
    int ans=0;
    for(int u=1;u<=n;u++)
    {
        bitset<N> b;
        for(int v:ng[u]) b[v]=1;
        if(deg[u]>=B) bit[id[u]=++tot]=b;
        for(int v:ng[u])
            if(v<u)
            {
                if(id[v]) ans+=(bit[id[v]]&b).count();
                else for(int x:ng[v]) ans+=b[x];
            }
    }
    cout<<(n+cnt+(ans/3)%mod)%mod<<"\n";
}

signed main()
{
    Code by ChthollyTree__
    int T;
    pw[0]=1;
    for(int i=1;i<N;i++) pw[i]=pw[i-1]*2%mod;
    cin>>T;
    while(T--) solve();
    return 0;
}