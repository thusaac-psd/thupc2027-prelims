#include <iostream>
#include <vector>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <queue>
#include<cmath>
#include<numeric>
#include<map>
#include<unordered_map>
#include <random>
#include <chrono>
#include<set>
#include<string>
#include<stack>
#include<functional>
#include<bitset>
using namespace std;
#define ll long long
#define ull unsigned long long
#define int long long
#define MOD 1000000007
tuple<int,int,int>fj(int x)
{
    int i = 0, j = 0;
    while (x % 2 == 0)
    {
        x /= 2; i++;
    }
    while (x % 3 == 0)
    {
        x /= 3; j++;
    }
    return{ i,j,x };
}
void solve()
{
    int n;
    cin >> n;
    vector<int>a(n);
    for (int i = 0; i < n; ++i)cin >> a[i];
    int sm = 0;
    for (auto i : a)
        sm += i;
    auto [A, B, g] = fj(sm);
    vector<vector<int>>c(A + 1, vector<int>(B + 1)), h(A + 1, vector<int>(B + 1)), v(A + 1, vector<int>(B + 1));
    vector<vector<vector<int>>>id(A + 1, vector<vector<int>>(B + 1));
    for (int k = 0; k < n; ++k)
    {
        auto [i, j, rm] = fj(a[k]);
        if (rm != g || i > A || j > B)
        {
            cout << "No\n"; return;
        }
        c[i][j]++;
        id[i][j].push_back(k + 1);
    }

    for (int i = 0; i <= A; ++i)
    {
        for (int j = 0; j <= B; ++j)
        {
            int k = c[i][j];
            if (i != 0) k += h[i - 1][j];
            if (j != 0) k += v[i][j - 1];
            if (i == A && j == B)
            {
                if (k != 1)
                {
                    cout << "No\n"; return;
                }
            }
            else if (i == A)
            {
                if (k % 3 != 0)
                {
                    cout << "No\n"; return;
                }
                v[i][j] = k / 3;
            }
            else if (j == B)
            {
                if (k % 2 != 0)
                {
                    cout << "No\n"; return;
                }
                h[i][j] = k / 2;
            }
            else
            {
                v[i][j] = (k % 2 + 2) % 2;
                h[i][j] = (k - 3 * v[i][j]) / 2;
            }
        }
    }

    for (int i = A - 1; i >= 0; --i)
    {
        for (int j = 0; j < B; ++j)
        {
            int tmp = 0;
            if (-h[i][j] <= 0)
                tmp = -h[i][j] / 3;
            else
                tmp = (2 - h[i][j]) / 3;
            int t = max(tmp, -v[i + 1][j]);
            h[i][j] += 3 * t;
            v[i + 1][j] += t;
            h[i][j + 1] -= t;
            v[i][j] -= 2 * t;
        }
    }
    for (int i = 0; i <= A; ++i)
    {
        for (int j = 0; j <= B; ++j)
        {
            if (h[i][j] < 0 || v[i][j] < 0)
            {
                cout << "No\n"; return;
            }
        }
    }
    vector<vector<int>>ans;
    for (int i = 0; i <= A; ++i)
    {
        for (int j = 0; j <= B; ++j)
        {
            auto get = [&]() {
                int x = id[i][j].back();
                id[i][j].pop_back();
                return x;
                };
            while (h[i][j] > 0)
            {
                h[i][j]--;
                vector<int>op = { get(),get() };
                sort(op.begin(), op.end());
                ans.push_back(op);
                id[i + 1][j].push_back(op[0]);
            }
            while (v[i][j] > 0)
            {
                v[i][j]--;
                vector<int>op = { get(),get(),get()};
                sort(op.begin(), op.end());
                ans.push_back(op);
                id[i][j+1].push_back(op[0]);
            }
        }
    }
    cout << "Yes\n";
    cout << ans.size()<<'\n';
    for (auto& i : ans)
    {
        cout << i.size() << " ";
        for (auto j : i)
            cout << j << " ";
        cout << '\n';
    }
    
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T = 1;
    cin >> T;
    while (T--)
        solve();
    return 0;
}
