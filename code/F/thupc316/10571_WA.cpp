#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;
template<class T, class U>
inline bool chmax(T& a, const U& b)
{
    return a < b ? a = b, true : false;
}
template<class T, class U>
inline bool chmin(T& a, const U& b)
{
    return a > b ? a = b, true : false;
}
constexpr size_t N = 200005;
int t, n;
ll a[N];
unordered_map<ll, int> mp2, mp3;
unordered_map<ll, vector<int>> pos;
map<ll, int> val;
vector<array<int, 4>> res;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    while (t--)
    {
        val.clear();
        mp2.clear();
        mp3.clear();
        pos.clear();
        res.clear();
        cin >> n;
        ll sum = 0;
        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
            sum += a[i];
            pos[a[i]].push_back(i);
            val[a[i]]++;
        }
        val.emplace(sum, 0);
        bool flag = true;
        for (ll i = val.begin()->first; i < sum; i = val.upper_bound(i)->first)
        {
            int &c = val[i], &x = mp2[i];
            if (c == 0) continue;
            if (c == 1)
            {
                if (i % 2 == 0)
                {
                    ll k = i / 2 * 3;
                    if (mp3[k] >= 2)
                    {
                        mp3[k] -= 2;
                        val[k] -= 2;
                        x += 3;
                        c += 3;
                    }
                }
                if (c == 1)
                {
                    flag = false;
                    break;
                }
            }
            if (i % 2 == 0)
            {
                ll k = i / 2 * 3;
                if (val[k] == 1 && mp3[k] == 1)
                {
                    val[k]--;
                    mp3[k]--;
                    x += 2;
                    c += 2;
                }
            }
            if (c & 1)
            {
                mp3[i * 3]++;
                val[i * 3]++;
                c -= 3;
            }
            while (c > 0)
            {
                mp2[i << 1]++;
                val[i << 1]++;
                c -= 2;
            }
        }
        cout << (flag ? "Yes\n" : "No\n");
        if (!flag) continue;
        for (const auto &i : val)
        {
            ll v = i.first;
            auto it = mp2.find(v << 1);
            sort(pos[v].begin(), pos[v].end(), greater<>());
            while (it != mp2.end() && it->second > 0)
            {
                it->second--;
                pos[v << 1].push_back(pos[v].back());
                res.push_back({2, pos[v].back(), 0, 0});
                pos[v].pop_back();
                res.back()[2] = pos[v].back();
                pos[v].pop_back();
            }
            it = mp3.find(v * 3);
            while (it != mp3.end() && it->second > 0)
            {
                it->second--;
                pos[v * 3].push_back(pos[v].back());
                res.push_back({3, pos[v].back(), 0, 0});
                pos[v].pop_back();
                res.back()[2] = pos[v].back();
                pos[v].pop_back();
                res.back()[3] = pos[v].back();
                pos[v].pop_back();
            }
        }
        cout << res.size() << '\n';
        for (auto &i : res)
        {
            cout << i[0] << ' ';
            for (int j = 1; j <= i[0]; j++)
            {
                cout << i[j] << " \n"[j == i[0]];
            }
        }
    }
    return 0;
}