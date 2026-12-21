#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mx = 1e6 + 3;
int n;
string st;
int a[mx], tot;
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
    for (int i = 0; i < (int)st.size(); i++)
        a[i + 1] = st[i] - '0';
}
void solve()
{
    cin >> n;
    if (n == 1 || n == 2)
    {
        cout << 1 << endl;
        read(1, 1);
        res();
        if (a[1] == 1)
            cout << 1 << endl;
        else
            cout << 2 << endl;
        return;
    }
    if (n == 3)
    {
        cout << 2 << endl;
        read(1, 1);
        read(2, 2);
        res();
        if (a[1])
            cout << 1 << endl;
        else if (a[2])
            cout << 2 << endl;
        else
            cout << 3 << endl;
        return;
    }
    if (n == 4)
    {
        cout << 2 << endl;
        read(1, 2);
        read(2, 3);
        res();
        if (a[1] && a[2])
            cout << 2 << endl;
        else if (a[1])
            cout << 1 << endl;
        else if (a[2])
            cout << 3 << endl;
        else
            cout << 4 << endl;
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
    if (a[1])
    {
        cout << 1 << endl;
        return;
    }
    if (a[m - 1])
    {
        if (n & 1)
            cout << n << endl;
        else
            cout << n - 1 << endl;
        return;
    }
    cout << n << endl;
}
signed main()
{
    solve();
    return 0;
}