#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void solve()
{
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    ll sum = accumulate(a.begin(), a.end(), 0LL);
    ll t = sum;
    int t2 = 0, t3 = 0;
    while (!(t % 2))
        t /= 2, t2++;
    while (!(t % 3))
        t /= 3, t3++;
    ll cnt[65][65] = {};
    ll R[65][65] = {};
    ll D[65][65] = {};
    vector<int> vec[65][65];
    for (int i = 1; i <= n; i++)
    {
        if (a[i] % t)
            return cout << "No\n", void();
        ll x = 1, cx = 0;
        ll y = 1, cy = 0;
        while (!(a[i] % (x * 3)))
            x *= 3, cx++;
        while (!(a[i] % (y * 2)))
            y *= 2, cy++;
        if (cx > t3 || cy > t2)
            return cout << "No\n", void();
        cnt[cx][cy]++;
        vec[cx][cy].emplace_back(i);
    }
    vector<tuple<int, int, int>> ans;
    for (int i = 0; i <= t3; i++)
    {
        ll need = 0;
        for (int j = 60; j >= 0; j--)
        {
            if (i == t3 && j == t2)
                need = 1;
            else
                need *= 2;
            // cout << i << ' ' << j << ' ' << cnt[i][j] << ' ' << need << '\n';
            if (cnt[i][j] >= need)
            {
                R[i][j] = need;
                cnt[i][j] -= need, need = 0;
                need = cnt[i][j] % 3 ? 3 - cnt[i][j] % 3 : 0;
                cnt[i + 1][j] += cnt[i][j] % 3 ? cnt[i][j] / 3 + 1 : cnt[i][j] / 3;
                D[i][j] = cnt[i][j] % 3 ? cnt[i][j] / 3 + 1 : cnt[i][j] / 3;
                cnt[i][j] %= 3;
            }
            else
            {
                R[i][j] = need;
                need -= cnt[i][j];
                cnt[i][j] = 0;
            }
        }
        if (need || cnt[i][0])
            return cout << "No\n", void();
        for (int j = 0; j <= 60; j++)
        {
            // sort(vec[i][j].begin(), vec[i][j].end());
            while (R[i][j] >= 2)
            {
                int x = vec[i][j].back();
                vec[i][j].pop_back();
                int y = vec[i][j].back();
                vec[i][j].pop_back();
                ans.emplace_back(x, y, 0);
                vec[i][j + 1].emplace_back(min(x, y));
                R[i][j] -= 2;
            }
            while (D[i][j] >= 1)
            {
                int x = vec[i][j].back();
                vec[i][j].pop_back();
                int y = vec[i][j].back();
                vec[i][j].pop_back();
                int z = vec[i][j].back();
                vec[i][j].pop_back();
                ans.emplace_back(x, y, z);
                vec[i + 1][j].emplace_back(min({x, y, z}));
                D[i][j] -= 1;
            }
        }
    }
    cout << "Yes\n";
    cout<<ans.size()<<endl;
    for (auto [x, y, z] : ans)
    {
        if (!z)
            cout << 2 << ' ' << x << ' ' << y << '\n';
        else
            cout << 3 << ' ' << x << ' ' << y << ' ' << z << '\n';
    }
}
int main()
{
    //freopen("a.in","r",stdin);
    //freopen("a.out","w",stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}