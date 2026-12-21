#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

void sol()
{
    int n;
    cin >> n;
    vector<pair<int, int>>V;
    V.push_back({1, n / 2});
    for (int l = 2, r = n - 1; l <= n / 2 || r >= n / 2 + 1; l ++, r --)
    {
        V.push_back({l, r});
    }
    assert(V.size() == (n + 1) / 2);
    cout << V.size() << endl;
    for (auto [l, r] : V) cout << l << ' ' << r << endl;

    string s;
    cin >> s;
    int f = (s[0] == '0'), x = (f ? n : 1);
    for (int l = 2, r = n - 1, i = 1; l <= n / 2 || r >= n / 2 + 1; l ++, r --, i ++)
    {
        if (s[i] == '1') 
        {
            if (f) x = r;
            else x = l;
        }
    }
    cout << x << endl;
}

int main()
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int T = 1;
    // cin >> T;
    while (T --) sol();

    return 0;
}
