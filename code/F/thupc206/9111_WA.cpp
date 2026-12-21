#include <bits/stdc++.h>
using namespace std;
template <typename T>
inline void _db(T x) { cerr << " {" << x << "}"; }
template <typename T, typename... Args>
inline void _db(T x, Args... temps) { _db(x), _db(temps...); }
#define de(...) cerr << "(l" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 2e5 + 5;
const int M = 70;
typedef long long ll;

int n, a2, a3;
ll a[N], d[M][M], p0[M][M], t0[M][M], z[M][M], p[M][M], t[M][M];
int id(int i, int j)
{
    return i * (a3 + 1) + j;
}
ll get(ll a, ll b)
{
    return (a % b + b) % b;
}
ll cal(ll a, ll b)
{
    return a / b - (a % b < 0);
}

void Main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    ll sum = accumulate(a + 1, a + n + 1, 0ll);
    ll st = sum;
    a2 = a3 = 0;
    while (st % 2 == 0)
        ++a2, st /= 2;
    while (st % 3 == 0)
        ++a3, st /= 3;
    for (int i = 0; i <= a2; i++)
        for (int j = 0; j <= a3; j++)
            d[i][j] = p0[i][j] = t0[i][j] = z[i][j] = p[i][j] = t[i][j] = 0;
    vector<vector<int>> b((a2 + 1) * (a3 + 1));
    for (int k = 1; k <= n; k++)
    {
        ll x = a[k];
        int i = 0, j = 0;
        while (x % 2 == 0)
            ++i, x /= 2;
        while (x % 3 == 0)
            ++j, x /= 3;
        if (x != st || i > a2 || j > a3)
            return cout << "No\n", void();
        ++d[i][j];
        b[id(i, j)].emplace_back(k);
    }
    ll rt = 0;
    for (int s = 0; s <= a2 + a3; s++)
    {
        for (int i = max(0, s - a3); i <= min(s, a2); i++)
        {
            int j = s - i;
            ll t = d[i][j] + (i ? p0[i - 1][j] : 0) + (j ? t0[i][j - 1] : 0);
            if (i == a2 && j == a3)
            {
                rt = t;
                continue;
            }
            if (i == a2)
            {
                if (t % 3 != 0)
                    return cout << "No\n", void();
                t0[i][j] = t / 3;
            }
            else if (j == a3)
            {
                if (t % 2 != 0)
                    return cout << "No\n", void();
                p0[i][j] = t / 2;
            }
            else
            {
                ll x = get(2 * t, 3);
                p0[i][j] = x;
                t0[i][j] = (t - 2 * x) / 3;
            }
        }
    }
    if (rt != 1)
        return cout << "No\n", void();
    if (a2 && a3)
    {
        for (int q = -a2 + 1; q <= a3 - 1; q++)
        {
            for (int i = 0; i < a2; i++)
            {
                int j = i + q;
                if (j < 0 || j >= a3)
                    continue;
                ll t = (j == 0 ? cal(p0[i][j], 3) : cal(p0[i][j] + z[i][j - 1], 3));
                t = min(t, (i == a2 - 1 ? t0[a2][j] : 2 * z[i + 1][j] + t0[i + 1][j]));
                z[i][j] = t;
            }
        }
        for (int i = 0; i < a2; i++)
        {
            for (int j = 0; j < a3; j++)
            {
                ll t = -0x3f3f3f3f3f3f3f3f;
                if (i == 0)
                    t = max(t, -cal(t0[0][j], 2));
                if (j == a3 - 1)
                    t = max(t, -p0[i][a3]);
                if (z[i][j] < t)
                    return cout << "No\n", void();
            }
        }
    }
    for (int i = 0; i <= a2; i++)
    {
        for (int j = 0; j <= a3; j++)
        {
            if (i < a2)
                p[i][j] = p0[i][j] - (j < a3 ? 3 * z[i][j] : 0) + (j ? z[i][j - 1] : 0);
            if (j < a3)
                t[i][j] = t0[i][j] - (i < a2 ? 2 * z[i][j] : 0) + (i ? z[i - 1][j] : 0);
            if (p[i][j] < 0 || t[i][j] < 0)
                return cout << "No\n", void();
        }
    }
    vector<tuple<int, int, int, int>> op;
    for (int s = 0; s <= a2 + a3; s++)
    {
        for (int i = max(0, s - a3); i <= min(s, a2); i++)
        {
            int j = s - i;
            auto &v = b[id(i, j)];
            if (i == a2 && j == a3)
            {
                if ((int)v.size() != 1)
                    return cout << "No\n", void();
                continue;
            }
            if ((int)v.size() != 2 * p[i][j] + 3 * t[i][j])
                return cout << "No\n", void();
            for (int k = 0; k < p[i][j]; k++)
            {
                int x = v.back();
                v.pop_back();
                int y = v.back();
                v.pop_back();
                op.emplace_back(2, x, y, 0);
                b[id(i + 1, j)].emplace_back(min(x, y));
            }
            for (int k = 0; k < t[i][j]; k++)
            {
                int x = v.back();
                v.pop_back();
                int y = v.back();
                v.pop_back();
                int z = v.back();
                v.pop_back();
                op.emplace_back(3, x, y, z);
                b[id(i, j + 1)].emplace_back(min({x, y, z}));
            }
        }
    }
    if ((int)b[id(a2, a3)].size() != 1 || (int)op.size() >= n)
        return cout << "No\n", void();
    cout << "Yes\n"
         << op.size() << endl;
    for (auto [o, x, y, z] : op)
    {
        if (o == 2)
            cout << 2 << ' ' << x << ' ' << y << endl;
        else
            cout << 3 << ' ' << x << ' ' << y << ' ' << z << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int TaskCnt = 1;
    cin >> TaskCnt;
    while (TaskCnt--)
        Main();

    return 0;
}