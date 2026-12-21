#include<bits/stdc++.h>
#define rep(i, a, b) for(int i = (a); i <= (b); i ++ )
#define repf(i, a, b) for(int i = (a); i >= (b); i -- )
typedef long long ll;
typedef unsigned long long ull;
using namespace std;
const int N = 3e5 + 10;
const int P = 1e9 + 7;
struct edge
{
    int x, y, z;
} e[N];
bool cmp(edge x, edge y)
{
    return x.z > y.z;
}
vector<int> v[N], g[N]; int Q[N];
bool vs1[N], vs2[N];
void dfs(int u, int op)
{
    if(op==0) vs1[u]=1; else vs2[u]=1;
    if(op == 0){
    for(int x : v[u])
    {
        if(! vs1[x]) dfs(x, op);
    }}
    else
    {
        for(auto x:g[u]) if(!vs2[x]) dfs(x, op);
    }
}
int fa[N];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }
int main()      
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, m; cin >> n >> m;
    rep(i, 1, m)
    {
        int x, y, z; cin >> x >> y >> z;
        e[i] = {x, y, z}; v[x].push_back(y); g[y].push_back(x);
    }
    int s, l; cin >> s >> l;
    rep(i, 1, l) cin >> Q[i];
    dfs(s, 0); rep(i, 1, l) dfs(Q[i], 1);
    rep(i,1,n)fa[i]=i;
    sort(e+1,e+1+m,cmp); ll ans = 0;
    rep(i,2,l)fa[Q[i]]=fa[Q[1]];
    rep(i,1,m)
    {
        int x=e[i].x,y=e[i].y;
        if(!vs1[x] || !vs2[y]) continue;
        x=find(x),y=find(y);
        if(x==y)ans+=e[i].z; else fa[x]=y;
    }
    cout << ans << '\n';
    return 0;
}