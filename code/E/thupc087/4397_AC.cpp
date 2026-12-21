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
    cout << (n + 1) / 2 << '\n';
    int half = n / 2;
    for (int i = 0; i < half; ++i)
    {
        cout << i + 1 << " " << i + half << '\n';
    }
    if (n & 1)
        cout << n << " " << n << '\n';
    cout.flush();
    string ans;
    cin >> ans;
    if ((n & 1) && ans.back() == '1')
    {
        cout << n << endl;
        return;
    }
    auto merge = [&](int& a, int& b, int c, int d)
        {
            a = max(a, c);
            b = min(b, d);
        };
    auto de = [&](int& a, int& b, int c, int d)
        {
            if (a < c)
            {
                b = min(b, d - 1);
            }
            if (b > d)
                a = max(a, d + 1);
        };
    int l = 1, r = n;
    for (int i = 0; i < half; ++i)
    {
        if (ans[i] == '1')
        {
            merge(l, r, i + 1, i + half);
        }
        else
        {
            de(l, r, i + 1, i + half);
        }
    }
    cout << l << endl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T = 1;
    //cin >> T;
    while (T--)
        solve();
    return 0;
}
