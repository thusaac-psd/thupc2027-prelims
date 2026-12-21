#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mx = 1e6 + 3;
int n;
string st;
int a[mx], tot;
bool vis[mx];
struct node
{
    int l;
    int r;
} e[mx];
void read(int l, int r)
{
    e[++tot].l = l;
    e[tot].r = r;
    cout << l << " " << r << "\n";
    cout.flush();
}
void res()
{
    cin >> st;
    for (int i = 0; i < st.size(); i++)
        a[i + 1] = st[i] - '0';
}
void solve()
{
    cin >> n;
    memset(vis, true, sizeof(vis));
    if (n == 1 || n == 2)
    {
        cout << 1 << endl;
        read(1, 1);
        res();
        if (a[0] == 1)
            cout << 1 << endl;
        else
            cout << 2 << endl;
        return;
    }
    int m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1; 2 * i + 1 <= n; i++)
    {
        read(2 * (i - 1) + 1, 2 * i + 1);
    }
    read(2, n - (n & 1 ? 1 : 2));
    res();
    int l = 1, r = n;
    for (int i = 1; i < m - 1; i++)
    {
        if (a[i] && a[i + 1])
        {
            cout << e[i].r << endl;
            return;
        }
    }
    if (a[m] == 1)
    {
        for (int i = 1; i < m; i++)
        {
            if (a[i])
            {
                cout << e[i].r - 1 << endl;
                return;
            }
        }
    }
    if (a[m] == 0)
    {
        bool flag = 0;
        for (int i = 1; i < m; i++)
        {
            if (a[i])
            {
                cout << e[i].l + 1 << endl;
                flag = 1;
                return;
            }
        }
        if (!flag)
            cout << n << endl;
    }
}
signed main()
{
    solve();
    return 0;
}