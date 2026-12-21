#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,a[200005];
struct Op
{
    int k;
    int i,j,l;
};
struct Rg
{
    unsigned long long s;
    explicit Rg(unsigned long long x)
        : s(x ? x : 0x9e3779b97f4a7c15ULL)
    {
    }
    unsigned long long nx()
    {
        s ^= s << 7;
        s ^= s >> 9;
        return s;
    }
    unsigned int bd(unsigned int x)
    {
        return x ? (unsigned int)(nx() % x) : 0;
    }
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
    int P,Q,bs,tg;
    int rn(int md,Rg &g,vector<Op> &o)
    {
        o.clear();
        map<int,vector<int>> v;
        for (int i = 1;i <= n;i++) v[a[i]].push_back(i);
        for (auto &e : v)
        {
            int x = e.first;
            vector<int> &w = e.second;
            if (w.empty()) continue;
            if (x == tg)
            {
                return w.size() == 1;
            }
            if (w.size() == 1) return 0;
            int p,q;
            fc(x,p,q);
            int A = (int)w.size();
            vector<pair<int,int>> op;
            if (p == P)
            {
                if (A % 3 != 0) return 0;
                op.push_back({0,A / 3});
            }
            else if (q == Q)
            {
                if (A % 2 != 0) return 0;
                op.push_back({A / 2,0});
            }
            else
            {
                int u = A & 1;
                while (u <= A / 3)
                {
                    op.push_back({(A - 3 * u) / 2,u});
                    u += 2;
                }
                if (op.empty()) return 0;
            }
            pair<int,int> pk;
            if (md == 0)
            {
                if (Q - q >= P - p)
                {
                    pk = op[0];
                    for (auto &e2 : op)
                    {
                        if (e2.second > pk.second) pk = e2;
                    }
                }
                else
                {
                    pk = op[0];
                    for (auto &e2 : op)
                    {
                        if (e2.second < pk.second) pk = e2;
                    }
                }
            }
            else if (md == 1)
            {
                if (A % 3 == 0)
                {
                    pk = op[0];
                    for (auto &e2 : op)
                    {
                        if (e2.second > pk.second) pk = e2;
                    }
                }
                else
                {
                    pk = op[0];
                    for (auto &e2 : op)
                    {
                        if (e2.second < pk.second) pk = e2;
                    }
                }
            }
            else if (md == 2)
            {
                pk = op[0];
                for (auto &e2 : op)
                {
                    if (e2.second < pk.second) pk = e2;
                }
            }
            else if (md == 3)
            {
                pk = op[0];
                for (auto &e2 : op)
                {
                    if (e2.second > pk.second) pk = e2;
                }
            }
            else
            {
                vector<pair<int,int>> sf;
                for (auto &e2 : op)
                {
                    int c2 = (int)v[2 * x].size() + e2.first;
                    int c3 = (int)v[3 * x].size() + e2.second;
                    if (2 * x != tg && c2 == 1) continue;
                    if (3 * x != tg && c3 == 1) continue;
                    sf.push_back(e2);
                }
                if (md == 4 && !sf.empty()) pk = sf[g.bd((unsigned int)sf.size())];
                else pk = op[g.bd((unsigned int)op.size())];
            }
            int t = pk.first;
            int u = pk.second;
            if (2 * t + 3 * u != A) return 0;
            int d = 0;
            for (int z = 0;z < t;z++)
            {
                int i = w[d++];
                int j = w[d++];
                if (i > j) swap(i,j);
                o.push_back({2,i,j,-1});
                v[2 * x].push_back(i);
            }
            for (int z = 0;z < u;z++)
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
        return 0;
    }
    void sv()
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
        int p0,q0;
        int b = fc(a[1],p0,q0);
        int f = 1;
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
        P = Q = 0;
        int t = s / b;
        while (t % 2 == 0) t /= 2,P++;
        while (t % 3 == 0) t /= 3,Q++;
        if (t != 1)
        {
            cout << "NO\n";
            return;
        }
        bs = b;
        tg = s;
        for (int i = 1;i <= n;i++)
        {
            int p,q;
            fc(a[i],p,q);
            if (p > P || q > Q)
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
        Rg g(712367821);
        vector<Op> o;
        int dn = 0;
        for (int md = 0;md <= 3 && !dn;md++)
        {
            if (rn(md,g,o)) dn = 1;
        }
        if (!dn)
        {
            int tn = (n <= 2000 ? 160 : 300);
            for (int h = 0;h < tn && !dn;h++)
            {
                if (rn(4,g,o)) dn = 1;
                if (!dn && rn(5,g,o)) dn = 1;
            }
        }
        if (!dn)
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
    while (T--) DoubleQlzn::sv();
    return 0;
}
