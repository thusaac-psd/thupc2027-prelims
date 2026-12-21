#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,a[200005];
struct Op
{
    int k;
    int i,j,l;
};
int fc(int x,int &p,int &q)
{
    p = q = 0;
    while (x % 2 == 0) x /= 2,p++;
    while (x % 3 == 0) x /= 3,q++;
    return x;
}
namespace DoubleQlzn
{
    void solve()
    {
        cin >> n;
        for (int i = 1;i <= n;i++) cin >> a[i];
        int s = 0;
        for (int i = 1;i <= n;i++) s += a[i];
        if (n == 1)
        {
            cout << "YES\n0\n";
            return;
        }
        int p0,q0,b = fc(a[1],p0,q0),f = 1;
        for (int i = 2;i <= n;i++)
        {
            int p,q;
            if (fc(a[i],p,q) != b)
            {
                f = 0;
                break;
            }
        }
        if (!f)
        {
            cout << "NO\n";
            return;
        }
        int P = 0,Q = 0;
        int t = s / b;
        while (t % 2 == 0) t /= 2,P++;
        while (t % 3 == 0) t /= 3,Q++;
        if (t != 1)
        {
            cout << "NO\n";
            return;
        }
        map<int,vector<int>> v;
        for (int i = 1;i <= n;i++)
        {
            int p1,q1;
            fc(a[i],p1,q1);
            if (p1 > P || q1 > Q)
            {
                f = 0;
                break;
            }
            v[a[i]].push_back(i);
        }
        if (!f)
        {
            cout << "NO\n";
            return;
        }
        vector<Op> o;
        int bd = 0;
        for (auto &e : v)
        {
            int x = e.first;
            vector<int> &w = e.second;
            if (x == s)
            {
                if (w.size() != 1) bd = 1;
                continue;
            }
            if (w.size() == 1)
            {
                bd = 1;
                break;
            }
            int p,q;
            int c = fc(x,p,q);
            if (c != b)
            {
                bd = 1;
                break;
            }
            int sz = (int)w.size();
            int s2 = 0,s3 = 0;
            if (p == P)
            {
                if (sz % 3 != 0)
                {
                    bd = 1;
                    break;
                }
                s3 = sz / 3;
            }
            else if (q == Q)
            {
                if (sz % 2 != 0)
                {
                    bd = 1;
                    break;
                }
                s2 = sz / 2;
            }
            else
            {
                int tr;
                if (q < Q && 3 * x != s && v[3 * x].size() == 1) tr = 1;
                else if (2 * x != s && v[2 * x].size() == 1) tr = 0;
                else tr = (Q - q >= P - p);
                if (tr)
                {
                    s3 = sz / 3;
                    if ((s3 - sz) % 2 != 0) s3--;
                    if (s3 < 0)
                    {
                        bd = 1;
                        break;
                    }
                    s2 = (sz - 3 * s3) / 2;
                }
                else
                {
                    s3 = sz % 2;
                    if (s3 > sz / 3)
                    {
                        bd = 1;
                        break;
                    }
                    s2 = (sz - 3 * s3) / 2;
                }
            }
            if (2 * s2 + 3 * s3 != sz)
            {
                bd = 1;
                break;
            }
            int d = 0;
            for (int z = 0;z < s2;z++)
            {
                int i = w[d++];
                int j = w[d++];
                if (i > j) swap(i,j);
                o.push_back({2,i,j,-1});
                v[2 * x].push_back(i);
            }
            for (int z = 0;z < s3;z++)
            {
                int i = w[d++];
                int j = w[d++];
                int k = w[d++];
                if (i > j) swap(i,j);
                if (j > k) swap(j,k);
                if (i > j) swap(i,j);
                o.push_back({3,i,j,k});
                v[3 * x].push_back(i);
            }
        }
        if (bd)
        {
            cout << "NO\n";
            return;
        }
        cout << "YES\n";
        cout << o.size() << '\n';
        for (auto e : o)
        {
            if (e.k == 2) cout << 2 << ' ' << e.i << ' ' << e.j << '\n';
            else cout << 3 << ' ' << e.i << ' ' << e.j << ' ' << e.l << '\n';
        }
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--) DoubleQlzn::solve();
    return 0;
}