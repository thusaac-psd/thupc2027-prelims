#pragma GCC optimize(2, "no-stack-protector", "fast-math")
#include <bits/stdc++.h>
using std::pair;
using std::sort;
using std::min;
using std::max;
using std::make_pair;
unsigned long long base = 29, mod = 1234567890123456737;

struct edge
{
    int u, v;
};

bool __begin;
char mem[16000001], *s[150001];
unsigned long long mpre[16000001], msuf[30000001], *pre[150001], *suf[150001];
int m[150001], lim[15000001], low[16000001], dfn[16000001], clk;
pair<unsigned long long, int> rnkpre[150001], rnksuf[150001];
edge edg[30000001];
bool __end;

bool tarjan(int x)
{
    clk++;
    low[x] = dfn[x] = clk;
    for(auto i = mpre[x - 1];i < mpre[x];i++)
    {
        const int j = (int)msuf[i];
        if(low[j])
        {
            low[x] = min(low[x], dfn[j]);
        }
        else
        {
            if(!tarjan(j))
            {
                return false;
            }
            low[x] = min(low[x], low[j]);
        }
    }
    return x == 1 || low[x] != dfn[x];
}

bool check(int x)
{
    int n = 0;
    for(int i = 1;i <= x;i++)
    {
        n = max(n, edg[i].u);
    }
    __builtin_memset(mpre + 1, 0, sizeof(unsigned long long) * (unsigned)n);
    __builtin_memset(msuf + 1, 0, sizeof(unsigned long long) * (unsigned)x);
    __builtin_memset(low + 1, 0, sizeof(int) * (unsigned)n);
    __builtin_memset(dfn + 1, 0, sizeof(int) * (unsigned)n);
    for(int i = 1;i <= x;i++)
    {
        mpre[edg[i].u]++;
    }
    unsigned long long j = 0;
    for(int i = 1;i <= n;i++)
    {
        j += mpre[i];
        mpre[i] = j - mpre[i];
    }
    for(int i = 1;i <= x;i++)
    {
        msuf[mpre[edg[i].u]] = (unsigned)edg[i].v;
        mpre[edg[i].u]++;
    }
    clk = 0;
    return tarjan(1) && clk == n;
}

int main()
{
    int n;
    __builtin_scanf("%d", &n);
    s[0] = mem;
    pre[0] = mpre;
    suf[0] = msuf;
    m[0] = 0;
    int len = INT_MAX;
    for(int i = 1;i <= n;i++)
    {
        s[i] = s[i - 1] + m[i - 1] + 1;
        pre[i] = pre[i - 1] + m[i - 1] + 1;
        suf[i] = suf[i - 1] + m[i - 1] + 1;
        __builtin_scanf("%s", s[i]);
        m[i] = (int)strlen(s[i]);
        for(int j = 0;j < m[i];j++)
        {
            pre[i][j] = (unsigned long long)(((__uint128_t)pre[i][j - 1] * base + (unsigned)(s[i][j] - 'a' + 1)) % mod);
        }
        unsigned long long pw = 1;
        for(int j = 0;j < m[i];j++)
        {
            suf[i][j] = (unsigned long long)(((__uint128_t)(s[i][m[i] - j - 1] - 'a' + 1) * pw + suf[i][j - 1]) % mod);
            pw = (unsigned long long)((__uint128_t)pw * base % mod);
        }
        len = min(len, m[i]);
    }
    int cnt = n, num = 0;
    for(int i = len;i >= 1;i--)
    {
        for(int j = 1;j <= n;j++)
        {
            rnkpre[j] = make_pair(pre[j][i - 1], j);
            rnksuf[j] = make_pair(suf[j][i - 1], j);
        }
        sort(rnkpre + 1, rnkpre + n + 1);
        sort(rnksuf + 1, rnksuf + n + 1);
        for(int j = 1, k = 1;j <= n && k <= n;)
        {
            if(rnkpre[j].first < rnksuf[k].first)
            {
                j++;
                continue;
            }
            if(rnkpre[j].first > rnksuf[k].first)
            {
                k++;
                continue;
            }
            const auto cur = rnkpre[j].first;
            cnt++;
            while(j <= n && rnkpre[j].first == cur)
            {
                num++;
                edg[num] = edge{cnt, rnkpre[j].second};
                j++;
            }
            while(k <= n && rnksuf[k].first == cur)
            {
                num++;
                edg[num] = edge{rnksuf[k].second, cnt};
                k++;
            }
        }
        lim[i] = num;
    }
    int l = 1, r = len, res = 0;
    while(l <= r)
    {
        const int mid = (l + r) >> 1;
        if(check(lim[mid]))
        {
            l = mid + 1;
            res = mid;
        }
        else
        {
            r = mid - 1;
        }
    }
    printf("%d\n", res);
    return 0;
}