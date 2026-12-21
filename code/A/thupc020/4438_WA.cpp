#include <bits/stdc++.h>
#define ll long long
using namespace std;
#ifdef pbds_could
#include <bits/extc++.h>
using namespace __gnu_pbds;
#endif
namespace usr
{
    string a, b;
    multiset<char> st1, st2;
    ll n, m;
    void solve(ll cas)
    {
        cin >> a >> b;
        n = a.size();
        m = b.size();
        a = '#' + a;
        b = '#' + b;
        for (int i = 1; i + 1 <= n; i++)
        {
            if (a[i] == a[i + 1]) {a[i] = a[i + 1] = '#';}
        }
        for (int i = 1; i + 1 <= m; i++)
        {
            if (b[i] == b[i + 1]) {b[i] = b[i + 1] = '#';}
        }
        if (a.size() % 2 != b.size() % 2)
        {
            cout << 0;
            return ;
        }
        st1.clear(); st2.clear();
        for (int i = 1; i <= n; i += 2)
        {
            if (i + 2 > n)
            {
                // cout << n << ' ';
                st1.insert(a[i]);
            }
            else if (a[i] == a[i + 2]) i += 2;
            else st1.insert(a[i]);
        }
        for (int i = 1; i <= m; i += 2)
        {
            if (i + 2 > m) { st2.insert(b[i]);}
            else if (b[i] == b[i + 2]) i += 2;
            else st2.insert(b[i]);
            // cout << i << ' ';
        }
        // for (auto &x : st1) cout << x << ' ';
        // cout << '\n';
        // for (auto &y : st2) cout << y << ' ';
        // if (st1 != st2) {cout << 0; return ;}
        // st1.clear(); st2.clear();
        for (int i = 2; i <= n; i += 2)
        {
            if (i + 2 > n)
            {
                // cout << i << ' ';
                st1.insert(a[i]);
            }
            else if (a[i] == a[i + 2]) i += 2;
            else st1.insert(a[i]);
        }
        for (int i = 2; i <= m; i += 2)
        {
            if (i + 2 > m) st2.insert(b[i]);
            else if (b[i] == b[i + 2]) i += 2;
            else st2.insert(b[i]);
        }
        // cout << (st1 == st2);
        ll cnt1 = st1.count('#'), cnt2 = st2.count('#');
        st1.erase('#'), st2.erase('#');
        for (auto &x : st2)
        {
            if (st1.count(x))
            {
                auto it = st1.find(x);
                st1.erase(it);
            }
            else
            {
                cnt1--;
            }
        }
        if (cnt1 >= 0 && cnt2 >= st1.size())
        {
            cout << 1;
        }
        else
        {
            cout << 0;
        }
    }
    void main()
    {
        // freopen(".in", "r", stdin);
        // freopen(".out", "w", stdout);
        ios::sync_with_stdio(0);
        cin.tie(0); cout.tie(0);



        ll T = 1, cas = 0;
        // cin >> cas;
        cin >> T;
        while (T--)
        {
            solve(cas);
            // cout << '\n';
        }
    }
}
int main()
{
    usr::main();
    return 0;
}