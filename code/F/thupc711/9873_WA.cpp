#include <bits/stdc++.h>
using namespace std;
#define ll long long
struct op
{
    int type;
    int a, b, c;
};
const int MAXN = 200005;
op as[MAXN];
int ot;
void solve()
{
    int n;
    cin >> n;
    map<ll, set<int>> mp;
    ll sum = 0;
    for (int i = 1; i <= n; i++)
    {
        ll x;
        cin >> x;
        mp[x].insert(i);
        sum += x;
    }

    ot = 0;
    bool ok = true;
    while (!mp.empty())
    {
        auto it = mp.begin();
        ll x = it->first;
        set<int> s;
        s.swap(it->second);
        mp.erase(it);
        ll z = s.size();
        if (x == sum)
        {
            if (z != 1 || !mp.empty())
                ok = false;
            break;
        }
        if (z < 2 || sum % x != 0)
        {
            ok = false;
            break;
        }
        ll v = sum / x;
        int i = 0, j = 0;
        while (v % 2 == 0)
        {
            v /= 2;
            i++;
        }
        while (v % 3 == 0)
        {
            v /= 3;
            j++;
        }
        if (v != 1)
        {
            ok = false;
            break;
        }
        auto ce = [&](ll a)
        {
            if (a > sum || sum % a != 0)
                return false;
            ll c = sum / a;
            while (c % 2 == 0)
                c /= 2;
            while (c % 3 == 0)
                c /= 3;
            return c == 1;
        };
        bool d = ce(2 * x);
        bool e = ce(3 * x);
        ll u = -1, w = -1;
        for (ll q = z % 2; q <= z / 3; q += 2)
        {
            ll p = (z - 3 * q) / 2;
            if (p > 0 && !d)
                continue;
            if (q > 0 && !e)
                continue;
            if (u == -1)
                u = q;
            w = q;
        }
        if (u == -1)
        {
            ok = false;
            break;
        }
        ll q;
        if (i > j)
            q = u;
        else if (j > i)
            q = w;
        else
            q = u;
        ll p = (z - 3 * q) / 2;
        while (p > 0)
        {
            auto it1 = s.begin();
            int h = *it1;
            s.erase(it1);
            auto it2 = s.begin();
            int l = *it2;
            s.erase(it2);
            as[ot++] = {2, h, l, 0};
            mp[2 * x].insert(h);
            p--;
        }
        while (q > 0)
        {
            auto it1 = s.begin();
            int h = *it1;
            s.erase(it1);
            auto it2 = s.begin();
            int l = *it2;
            s.erase(it2);
            auto it3 = s.begin();
            int v_val = *it3;
            s.erase(it3);
            as[ot++] = {3, h, l, v_val};
            mp[3 * x].insert(h);
            q--;
        }
    }
    if (!ok)
    {
        cout << "No\n";
    }
    else
    {
        cout << "Yes\n";
        cout << ot << "\n";
        for (int i = 0; i < ot; i++)
        {
            cout << as[i].type << " " << as[i].a << " " << as[i].b;
            if (as[i].type == 3)
                cout << " " << as[i].c;
            cout << "\n";
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}