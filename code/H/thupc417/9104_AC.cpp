#include <bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define mp make_pair
#define fi first
#define se second
const int N = 2e6 + 10;
#define int long long
int read()
{
    int x = 0, f = 1;
    char c = getchar();
    while (c < '0' || c > '9')
    {
        if (c == '-') f = -1;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
    {
        x = (x << 1) + (x << 3) + (c ^ 48);
        c = getchar();
    }
    return x * f;
}
int t, n;
int a[N], rt[N];
int p1[N], p2[N], minn[N];
vector<int> v[N];
struct Merge
{
    int tot;
    struct node
    {
        int val, ls, rs, d;
    }t[N * 4];
    int build(int v)
    {
        tot++;
        t[tot].val = v;
        t[tot].ls = t[tot].rs = 0;
        t[tot].d = 1;
        return tot;
    }
    int merge(int x, int y)
    {
        if (!x || !y) return x | y;
        if (t[x].val < t[y].val) swap(x, y);
        t[x].rs = merge(t[x].rs, y);
        if (t[t[x].rs].d > t[t[x].ls].d) swap(t[x].ls, t[x].rs);
        t[x].d = t[t[x].rs].d + 1;
        return x;
    }
    int top(int x) {return t[x].val;}
    int pop(int x) {return merge(t[x].ls, t[x].rs);}
}T;
void dfs(int x, int fa)
{
    rt[x] = 0;
    for (int y : v[x])
    {
        if (y == fa) continue;
        dfs(y, x);
        int C = a[y] - a[x], cur1 = p1[y] + max(0ll, C), cur2 = p2[y] + min(0ll, C);
        rt[x] = T.merge(rt[x], T.build(cur1));
        rt[x] = T.merge(rt[x], T.build(cur2));
        minn[x] += minn[y];
    }
    while (rt[x] && T.t[rt[x]].val < max(0ll, -a[x])) rt[x] = T.pop(rt[x]);
    // cout << x << endl;
    // cout << rt[x] << endl;
    if (!rt[x]) p1[x] = p2[x] = max(0ll, -a[x]);
    else
    {
        p1[x] = T.t[rt[x]].val;
        rt[x] = T.pop(rt[x]);
        if (!rt[x] || T.t[rt[x]].val < max(0ll, -a[x])) p2[x] = max(0ll, -a[x]);
        else p2[x] = T.t[rt[x]].val;
    }
    // cout << x << ' ' << p1[x] << ' ' << p2[x] << endl;
}
signed main()
{
    t = read();
    while (t--)
    {
        n = read();
        for (int i = 1; i <= n; i++) a[i] = read(), v[i].clear();
        for (int i = 1; i <= n; i++) p1[i] = p2[i] = minn[i] = 0;
        T.tot = 0;
        for (int i = 1; i < n; i++)
        {
            int x = read(), y = read();
            v[x].push_back(y), v[y].push_back(x);
        }
        dfs(1, 0);
        printf("%lld\n", minn[1] + p1[1] + p2[1] + a[1]);
    }
    return 0;
}