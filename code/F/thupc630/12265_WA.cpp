#include <bits/stdc++.h>
using namespace std;

using LL = long long;
namespace IO
{
    constexpr int S = 1 << 20;
    char b1[S], *p1, *p2;
    char b2[S], *p3 = b2;
    
    #define G (p1 == p2 && (p2 = (p1 = b1) + fread(b1, 1, S, stdin)), *p1 ++)
    #define P (p3 == b2 + S && (p3 = b2, fwrite(b2, S, 1, stdout)), *p3 ++)

    LL R()
    {
        LL x = 0; int c = G, f = 0;
        while (!isdigit(c)) f |= c == '-', c = G;
        while (isdigit(c)) x = x * 10 + (c & 15), c = G;
        return f ? -x : x;
    }

    void W(LL x)
    {
        static char stk[20]; int top = 0;
        do stk[top ++] = x % 10 | '0', x /= 10; while (x);
        while (top --) P = stk[top];
        P = '\n';
    }

    void flush() {fwrite(b2, p3 - b2, 1, stdout), p3 = b2;}

    #undef G
    #undef P
}
using IO::R;
using IO::W;

constexpr int N = 2e5 + 5, M = 80;

int n;
LL arr[N];
vector <int> idx[M][M];
vector <array <int, 4>> ops;
LL lim[M];

void merge(vector <int> &src, vector <int> &tar, int d)
{
    array <int, 4> op {d, 0, 0, 0};
    for (int i = 1; i <= d; i ++)
        op[i] = src.back(), src.pop_back();
    int k = *min_element(op.begin() + 1, op.begin() + d + 1);
    tar.push_back(k), ops.push_back(op);
}

int solve()
{
    LL asum = 0; n = R();
    for (int i = 1; i <= n; i ++)
        arr[i] = R(), asum += arr[i];

    int r = 0, c = 0;
    while (asum % 2 == 0) asum /= 2, ++r;
    while (asum % 3 == 0) asum /= 3, ++c;
    for (int i = 0; i <= r; i ++)
        for (int j = 0; j <= r; j ++)
            vector <int> ().swap(idx[i][j]);

    for (int i = 1; i <= n; i ++)
    {
        int x = 0, y = 0;
        while (arr[i] % 2 == 0) arr[i] /= 2, ++x;
        while (arr[i] % 3 == 0) arr[i] /= 3, ++y;
        if (arr[i] != asum || x > r || y > c) return 0;
        idx[x][y].push_back(i);
    }

    vector <array <int, 4>> ().swap(ops);
    for (int i = 0; i < r; i ++)
    {
        LL req = 0;
        for (int j = c; j >= 0; j --)
        {
            LL lef = (LL)idx[i][j].size() - 3 * req;
            lim[j] = lef < 0 ? -lef : lef % 2, req = lim[j];
        }
        if (lim[0]) return 0;
        for (int j = 0; j <= c; j ++)
        {
            auto &src = idx[i][j];
            if (j < c)
                for (LL k = 0; k < lim[j + 1]; k ++)
                    merge(src, idx[i][j + 1], 3);
            while (!src.empty()) merge(src, idx[i + 1][j], 2);
        }
    }
    for (int j = 0; j < c; j ++)
    {
        auto &src = idx[r][j];
        if (src.size() % 3) return 0;
        while (!src.empty()) merge(src, idx[r][j + 1], 3);
    }
    if (idx[r][c].size() != 1) return 0;

    printf("Yes\n%d\n", ops.size());
    for (auto [d, x, y, z] : ops)
    {
        printf("%d %d %d", d, x, y);
        if (d == 3) printf(" %d", z);
        puts("");
    }
    return 1;
}

int main()
{
    for (int T = R(); T --> 0; )
        if (!solve()) puts("No");

    IO::flush();
    return 0;
}
