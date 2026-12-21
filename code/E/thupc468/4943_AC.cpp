
#include <bits/stdc++.h>
using namespace std;

#define int long long
#ifdef ONLINE_JUDGE
#define debug(...) ((void)0)
#else
void err() { cerr << endl; }
template<typename T, typename... Args>
void err(T x, Args... y) {
    cerr << x << ' ';
    err(y...);
}
#define debug(y...) err(y)
#endif

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

void solve() {
    int n;
    cin >> n;

    if (n == 2) {
        cout << 1 << endl;
        cout << "1 1" << endl;

        int x;
        cin >> x;

        if (x == 1) {
            cout << 1 << endl;
        } else {
            cout << 2 << endl;
        }

        return;
    }

    vector<array<int, 2>> ans;

    int len = n / 2;

    for (int i = len; i <= n - 1; i++) {
        ans.push_back({i - len + 1, i});
    }

    cout << ans.size() << endl;

    for (auto [l, r] : ans) {
        cout << l << ' ' << r << endl;
    }

    string s;
    cin >> s;

    int cnt = 0;
    s += '0';
    ans.push_back({n - len + 1, n});

    for (int i = 0; i < s.size(); i++) {
        auto [l, r] = ans[i];

        if (s[i] == '1') {
            cnt ++;
        }
    }
    

    if (s.size() >= 2) {
        if (s[0] == '1' && s[1] == '0') {
            cout << 1 << '\n';
            return;
        }
        if (!cnt) {
            cout << n << '\n';
            return;
        }
        if (s[s.size() - 1] == '1' && s[s.size() - 2] == '0') {
            cout << n - 1 << '\n';
            return;
        }
    }

    for (int i = 1; i < s.size(); i++) {
        auto [l, r] = ans[i];

        if (s[i] == '1' && s[i - 1] == '0') {
            cout << r << endl;
            return;
        }
    }

    for (int i = s.size() - 2; i >= 0; i--) {
        auto [l, r] = ans[i];

        if (s[i] == '1' && s[i + 1] == '0') {
            cout << l << endl;
            return;
        }
    }

    cout << cnt << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--) solve();
    return 0;
}