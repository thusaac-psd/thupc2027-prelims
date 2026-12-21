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

void solve()
{
    int n;
    cin >> n;
    vector<int>a(n + 1);
    for (int i = 1; i <= n; ++i)cin >> a[i];
    vector<vector<int>>edges(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    int ans = 0;
    vector<int>op1(n + 1), op2(n + 1);
    auto upd = [&](int u, int x)
        {
            if (x >= op1[u])
            {
                op2[u] = op1[u];
                op1[u] = x;
            }
            else if (x > op2[u])
                op2[u] = x;
        };
    function<void(int, int)>dfs = [&](int u, int fa) {
        for (auto v : edges[u])
        {
            if (v == fa)continue;
            dfs(v, u);
            int A = max(a[v], 0LL) - max(a[u], 0LL);
            int B = max(-a[v], 0LL) - max(-a[u], 0LL);
            if (A < B) swap(A, B);
            upd(u, op1[v] + A);
            upd(u, op2[v] + B);
            
        }
        };
    dfs(1, 0);
    cout << abs(a[1]) + op1[1] + op2[1] << '\n';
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
