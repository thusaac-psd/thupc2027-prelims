
#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>
#include <tuple>
using namespace std;

#define MAXN 200005
#define M2 62
#define M3 42

using ll = long long;
using tii = tuple<int, int, int>;

int n;

ll a[MAXN], sa;

vector<int> pos[M3][M2];
int buc[M3][M2];
int up[M3][M2], ri[M3][M2];

void solve()
{
    cin >> n;
    sa = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        sa += a[i];
    }
    int r3 = 0, r2 = 0;
    while (sa % 3 == 0)
    {
        r3++;
        sa /= 3;
    }
    while (~sa & 1)
    {
        r2++;
        sa >>= 1;
    }
    for (int i = 1; i <= n; i++)
    {
        if (a[i] % sa)
        {
            cout << "No\n";
            return;
        }
        a[i] /= sa;
    }
    memset(buc, 0, sizeof(buc));
    memset(up, 0, sizeof(up));
    memset(ri, 0, sizeof(ri));
    for (int i = 0; i <= r3; i++)
    {
        for (int j = 0; j <= r2; j++)
        {
            pos[i][j].clear();
        }
    }
    for (int i = 1; i <= n; i++)
    {
        int c2 = 0, c3 = 0;
        while (a[i] % 3 == 0)
        {
            c3++;
            a[i] /= 3;
        }
        while (~a[i] & 1)
        {
            c2++;
            a[i] >>= 1;
        }
        buc[c3][c2]++;
        pos[c3][c2].push_back(i);
    }
    for (int i = 0; i < r3; i++)
    {
        for (int j = r2; ~j; j--)
        {
            buc[i][j] -= 2 * up[i][j];
            while (buc[i][j] > 0)
            {
                ri[i][j]++;
                buc[i][j] -= 3;
                buc[i + 1][j]++;
            }
            if (!j && buc[i][j])
            {
                cout << "No\n";
                return;
            }
            up[i][j - 1] += -buc[i][j];
        }
    }
    for (int j = 0; j < r2; j++)
    {
        if (buc[r3][j] & 1)
        {
            cout << "No\n";
            return;
        }
        up[r3][j] = buc[r3][j] >> 1;
        buc[r3][j + 1] += up[r3][j];
        buc[r3][j] = 0;
    }
    cout << "Yes\n";
    vector<tii> op;
    for (int i = 0; i <= r3; i++)
    {
        for (int j = 0; j <= r2; j++)
        {
            while (up[i][j]--)
            {
                int u = pos[i][j].back();
                pos[i][j].pop_back();
                int v = pos[i][j].back();
                pos[i][j].pop_back();
                if (u > v)
                {
                    swap(u, v);
                }
                pos[i][j + 1].push_back(u);
                op.emplace_back(u, v, 0);
            }
            while (ri[i][j]--)
            {
                int u = pos[i][j].back();
                pos[i][j].pop_back();
                int v = pos[i][j].back();
                pos[i][j].pop_back();
                int w = pos[i][j].back();
                pos[i][j].pop_back();
                if (u > v)
                {
                    swap(u, v);
                }
                if (u > w)
                {
                    swap(u, w);
                }
                if (v > w)
                {
                    swap(v, w);
                }
                pos[i + 1][j].push_back(u);
                op.emplace_back(u, v, w);
            }
        }
    }
    cout << op.size() << '\n';
    for (auto [u, v, w] : op)
    {
        if (w)
        {
            cout << "3 " << u << ' ' << v << ' ' << w << '\n';
        }
        else
        {
            cout << "2 " << u << ' ' << v << '\n';
        }
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
