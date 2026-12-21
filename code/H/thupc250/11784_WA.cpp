#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>
using namespace std;

inline int read()
{
    int f = 1, x = 0;
    char ch = getchar();
    while (ch < '0' || '9' < ch)
    {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while ('0' <= ch && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = getchar();
    }
    return f * x;
}

const int NR = 2e6 + 10;
long long a[NR];

struct edge
{
    int nxt, to;
} e[NR * 2];

int head[NR], mtot;

void add(int x, int y)
{
    e[++mtot] = (edge){head[x], y};
    head[x] = mtot;
}

long long b[NR], c[NR];
long long ans;

void dfs(int x, int fa)
{
    vector<long long> vb, vc;
    vb.push_back(0);
    vc.push_back(0);
    int sz = 1;
    for (int i = head[x]; i != -1; i = e[i].nxt)
    {
        int y = e[i].to;
        if (y == fa) continue;
        dfs(y, x);
        vb.push_back(b[y]);
        vc.push_back(c[y]);
        sz ++;
    }
    sort(vb.begin(), vb.end());
    sort(vc.begin(), vc.end());
    vector<long long> sb(sz), sc(sz);
    sb[0] = vb[0];
    sc[0] = vc[0];
    for (int i = 1; i < sz; i ++)
    {
        sb[i] = sb[i - 1] + vb[i];
    }
    for (int i = 1; i < sz; i ++)
    {
        sc[i] = sc[i - 1] + vc[i];
    }
    long long mn = 1e18;
    {
        long long tb = max(vb.back(), 0 + a[x]);
        long long tc = tb - a[x];
        int pb = upper_bound(vb.begin(), vb.end(), tb) - vb.begin() - 1;
        int pc = upper_bound(vc.begin(), vc.end(), tc) - vc.begin() - 1;
        long long now = - sb[pb] - sc[pc];
        now -= (sz - 1 - pb) * tb;
        now -= (sz - 1 - pc) * tc;
        if (now < mn)
        {
            mn = now;
            b[x] = tb;
            c[x] = tc;
        }
    }
    {
        long long tc = max(vc.back(), 0 - a[x]);
        long long tb = tc + a[x];
        int pb = upper_bound(vb.begin(), vb.end(), tb) - vb.begin() - 1;
        int pc = upper_bound(vc.begin(), vc.end(), tc) - vc.begin() - 1;
        long long now = - sb[pb] - sc[pc];
        now -= (sz - 1 - pb) * tb;
        now -= (sz - 1 - pc) * tc;
        if (now < mn)
        {
            mn = now;
            b[x] = tb;
            c[x] = tc;
        }
    }
    ans += mn + b[x] + c[x];
    //printf("x = %d, b = %lld, c = %lld, mn = %lld\n", x, b[x], c[x], mn);
}

int main()
{
    int T = read();
    while (T --)
    {
        int n = read();
        memset(head, -1, sizeof(int) * (n + 5));
        mtot = 0;
        for (int i = 1; i <= n; i ++)
        {
            a[i] = read();
        }
        for (int i = 1; i < n; i ++)
        {
            int x = read(), y = read();
            add(x, y);
            add(y, x);
        }
        ans = 0;
        dfs(1, 0);
        printf("%lld\n", ans);
    }
    return 0;
}