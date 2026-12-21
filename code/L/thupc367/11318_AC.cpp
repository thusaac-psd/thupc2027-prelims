#include<bits/stdc++.h>

using namespace std;

#define ll long long

const int maxn = 2002;
const int maxm = maxn * 32;
const int mod = 1e9 + 7;

#define mid ((l + r) >> 1)
#define lson (ls[u])
#define rson (rs[u])

int add(int x,int y)
{
    x += y;
    if(x >= mod) x -= mod;
    return x;
}

int n,k;
vector<int> G[maxn];
int a[maxn],p[maxn],rk[maxn],rt[maxn];

int ls[maxm],rs[maxm],val[maxm],tot;
int newnode()
{
    tot++;
    ls[tot] = rs[tot] = val[tot] = 0;
    return tot;
}
void update(int &u,int l,int r,int x,int k)
{
    if(!u) u = newnode();
    val[u] = add(val[u],k);
    if(l == r) return;
    if(x <= mid) update(lson,l,mid,x,k);
    else update(rson,mid + 1,r,x,k);
}

int merge(int u,int v,int l,int r)
{
    if(!u || !v) return u + v;
    val[u] = add(val[u],val[v]);
    if(l == r) return u;
    ls[u] = merge(ls[u],ls[v],l,mid);
    rs[u] = merge(rs[u],rs[v],mid + 1,r);
    return u;
}

// f[md] 的 dp，以及 \sum f[t]
void query(int u,int md,int &c,int &b)
{
    c = b = 0;
    if(md >= n) return;
    int l = 0,r = n - 1;
    while(u && l < r)
    {
        if(md <= mid) 
        {
            b = add(b,val[rs[u]]);
            u = ls[u],r = mid;
        }
        else
        {
            u = rs[u];
            l = mid + 1;
        }
    }

    if(u != 0) c = val[u];
    return;
}


bool cmp(int x,int y)
{
    if(a[x] == a[y]) return x < y;
    return a[x] < a[y];
}


int idx[maxn],fa[maxn],dep[maxn],vis[maxn];



int dist[maxn][maxn],dp[maxn];
void dfs_(int u, int fa, int p) {
    for (auto v : G[u]) {
        if (v != fa) {
            dist[p][v] = dist[p][u] + 1;
            dfs_(v, u, p);
        }
    }
}

void solve()
{
    cin >> n >> k;
    for(int i = 1;i <= n;i++) G[i].clear();
    for(int i = 1;i < n;i++)
    {
        int u,v;cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    for(int i = 1;i <= n;i++) cin >> a[i],p[i] = i;


    if (k > 0 || (abs(k) & 1)) {
        for (int i = 1; i <= n; ++i) dfs_(i, 0, i), dist[i][i] = 0;
        ll ans = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                if (dist[i][j] + k == abs(a[i] - a[j])) {
                    ++ans;
                    // cout << i << ' ' << j << ' ' << dist[i][j] << endl;
                }
            }
        }

        ans %= mod;
        cout << (ans + n) % mod << "\n";
        return;
    }


    sort(p + 1,p + n + 1,cmp);
    for(int i = 1;i <= n;i++) rk[p[i]] = i;

    int ans = 0;
    for(int x = 1;x <= n;x++)
    {
        int len = 1;
        idx[1] = x;
        fa[x] = dep[x] = 0;
        for(int i = 1;i <= len;i++)
        {
            int u = idx[i];
            for(int v : G[u])
            {
                if(v == fa[u]) continue;
                fa[v] = u;
                dep[v] = dep[u] + 1;
                idx[++len] = v;
            }
        }

        for(int u = 1;u <= n;u++)
        {
            vis[u] = (rk[u] > rk[x]);
            vis[u] &= (a[u] - a[x] == dep[u] + k);
        }

        if(k == 0)
        {
            for(int i = n;i >= 1;i--)
            {
                int u = idx[i],s = 0;
                for(int v : G[u]) 
                {
                    if(fa[v] != u) continue;
                    s = add(s,dp[v]);
                }
                dp[u] = vis[u] ? add(add(s,s),1) : s;
            }
            ans = add(ans,add(dp[x],1));
            continue;
        }

        int h = -k / 2;
        tot = 0;

        for(int i = n;i;i--)
        {
            int u = idx[i],md = dep[u] + h;
            rt[u] = 0;

            int sc,sb;sc = sb = 0;
            int nw = 0,np = 1;

            for(int v : G[u])
            {
                if(fa[v] != u) continue;
                int c,b;
                query(rt[v],md,c,b);

                nw = 1ll * nw * (c + 1) % mod;
                nw = add(nw,1ll * b * np % mod);
                np = 1ll * np * (c + 1) % mod;

                sc = add(sc,c),sb = add(sb,b);
                rt[u] = merge(rt[u],rt[v],0,n-1);
            }

            int cg = (1ll * np + nw - 1 - sb - sc) % mod;
            if(cg < 0) cg += mod;
            if(cg) update(rt[u],0,n-1,md,cg);
            if(vis[u]) update(rt[u],0,n-1,dep[u],1);
        }
        ans = add(ans,add(val[rt[x]],1));
    }
    cout << ans << '\n';
    return;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int t;cin >> t;
    while(t--) solve();
    return 0;
}