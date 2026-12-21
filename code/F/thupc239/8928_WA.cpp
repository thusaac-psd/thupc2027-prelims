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
const int N = 200005;

int n;
int a[N];
int getv2 (int x)
{
    int ans = 0;
    while (x % 2 == 0) x /= 2, ans ++ ;
    return ans;
}
int getv3 (int x)
{
    int ans = 0;
    while (x % 3 == 0) x /= 3, ans ++ ;
    return ans;
}
int calc (int x)
{
    while (x % 2 == 0) x /= 2;
    while (x % 3 == 0) x /= 3;
    return x;
}
vector <int> vec[105][105];
struct node { int d, x, y, z; } ans[N]; int tot; 
void solve ()
{
    cin >> n;
    int sum = 0;
    for (int i = 1; i <= n; i ++ )
    {
        cin >> a[i];
        sum += a[i];
    }
    int t = calc (a[1]);
    for (int i = 2; i <= n; i ++ )
    {
        if (calc (a[i]) != t)
        {
            cout << "No\n";
            return;
        }
    }
    if (sum % t != 0)
    {
        cout << "No\n";
        return;
    }
    int v = sum / t;
    int X = getv2 (v), Y = getv3 (v);
    int tmp = v;
    while (tmp % 2 == 0) tmp /= 2;
    while (tmp % 3 == 0) tmp /= 3;
    if (tmp != 1)
    {
        cout << "No\n";
        return;
    }
    for (int i = 0; i <= Y + 1; i ++ )
    {
        for (int j = 0; j <= 65; j ++ )
            vec[i][j].clear ();
    }
    tot = 0;
    for (int i = 1; i <= n; i ++ )
    {
        int cur = a[i] / t;
        int x = getv2 (cur), y = getv3 (cur);
        if (y > Y)
        {
            cout << "No\n";
            return;
        }
        vec[y][x].push_back (i);
    }
    for (int y = 0; y < Y; y ++ )
    {
        for (int x = 0; x <= 65; x ++ )
        {
            if (vec[y][x].empty ())
                continue;
            int sz = (int)vec[y][x].size ();
            int dapingguo8 = sz % 3;
            int k = 0;
            if (dapingguo8 == 1) k = 2;
            else if (dapingguo8 == 2) k = 1;
            if (sz < k * 2)
            {
                cout << "No\n";
                return;
            }
            for (int j = 0; j < k; j ++ )
            {
                int u = vec[y][x].back (); vec[y][x].pop_back ();
                int v = vec[y][x].back (); vec[y][x].pop_back ();
                ans[ ++ tot] = {2, u, v, 0};
                vec[y][x + 1].push_back (min (u, v));
            }
            while ((int)vec[y][x].size () >= 3)
            {
                int u = vec[y][x].back (); vec[y][x].pop_back ();
                int v = vec[y][x].back (); vec[y][x].pop_back ();
                int w = vec[y][x].back (); vec[y][x].pop_back ();
                ans[ ++ tot] = {3, u, v, w};
                vec[y + 1][x].push_back (min ({u, v, w}));
            }
        }
    }
    for (int x = 0; x <= 65; x ++ )
    {
        if (x < X)
        {
            if ((int)vec[Y][x].size () % 2 != 0)
            {
                cout << "No\n";
                return;
            }
            while (!vec[Y][x].empty ())
            {
                int u = vec[Y][x].back (); vec[Y][x].pop_back ();
                int v = vec[Y][x].back (); vec[Y][x].pop_back ();
                ans[ ++ tot] = {2, u, v, 0};
                vec[Y][x + 1].push_back (min (u, v));
            }
        }
        else if (x == X)
        {
            if (vec[Y][x].size () != 1)
            {
                cout << "No\n";
                return;
            }
        }
        else
        {
            if (!vec[Y][x].empty ())
            {
                cout << "No\n";
                return; 
            }
        }
    }
    cout << "Yes\n" << tot << endl;
    for (int i = 1; i <= tot; i ++ )
    {
        if (ans[i].d == 2)
            cout << 2 << " " << ans[i].x << " " << ans[i].y << endl;
        else
            cout << 3 << " " << ans[i].x << " " << ans[i].y << " " << ans[i].z << endl;
    }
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
