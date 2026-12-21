bool ST_Mem;
# include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
# define int long long 
# define lc (u << 1)
# define rc (u << 1 | 1)
# define fi first
# define se second
# define endl '\n'

struct node
{
    int x, y; 
    node () { }
    node (int _x, int _y) : x (_x), y (_y) {}
    node operator + (const node &t) const { return node (x + t.x, y + t.y); }
    node operator - (const node &t) const { return node (x - t.x, y - t.y); }
    bool operator == (const node &t) const { return x == t.x && y == t.y; }
} p[4], q[4], v[4];
void solve ()
{
    for (int i = 1; i <= 3; i ++ )
        cin >> p[i].x >> p[i].y;
    for (int i = 1; i <= 3; i ++ )
        cin >> q[i].x >> q[i].y;
    v[1] = p[2] - p[1], v[2] = p[3] - p[2], v[3] = p[1] - p[3];
    node mat[6][2] = 
    {
        {v[1], v[2]},
        {v[3], v[2]},
        {v[2], v[1]},
        {v[1], v[3]},
        {v[2], v[3]},
        {v[3], v[1]}
    };
    bool flag = 0;
    for (int i = 0; i < 6; i ++ )
    {
        if (mat[i][0] == q[2] - q[1] && mat[i][1] == q[3] - q[2])
        {
            flag = 1;
            break;
        }
    }
    if (!flag)
    {
        cout << "No\n";
        return;
    }
    node d = q[1] - p[1];
    int det = v[1].x * v[2].y - v[1].y * v[2].x;
    int num1 = d.x * v[2].y - d.y * v[2].x, num2 = v[1].x * d.y - v[1].y * d.x;
    if (num1 % det != 0 || num2 % det != 0)
    {
        cout << "No\n";
        return;
    }
    if ((num1 / det + num2 / det) % 3 != 0)
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
}
bool ED_Mem;
signed main ()
{
    // freopen ("test.in", "r", stdin); freopen ("test.out", "w", stdout);
    ios::sync_with_stdio (0); cin.tie (0); cout.tie (0);
    int T = 1; cin >> T;
    while (T -- )
        solve ();
    cerr << "Used Time : " << (double)clock () / CLOCKS_PER_SEC << "s" << endl;
    cerr << "Used Memory : " << abs (&ED_Mem - &ST_Mem) / 1024 / 1024 << "MiB\n";
    return 0;
}
/*
g++ -std=c++14 -Wall -Wextra -O2 "-Wl,--stack=200000000" genshin.cpp -o genshin.exe
genshin.exe

*/
