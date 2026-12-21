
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

    if (n == 3) {
        cout << 2 << endl;
        cout << "1 2" << endl;
        cout << "2 3" << endl;

        string s;
        cin >> s;

        if (s[0] == '1' && s[1] == '0') {
            cout << 1 << endl;
        } else if (s[0] == '1' && s[1] == '1') {
            cout << 2 << endl;
        } else {
            cout << 3 << endl;
        }

        return;
    }

    cout << n - 2 << endl;
    for (int i = 2; i < n; i++) {
        cout << i - 1 << ' ' << i << endl;
    }

    string s;
    cin >> s;

    for (int i = 0; i + 1 < s.size(); i++) {
        if (s[i] == s[i + 1] && s[i] == '1') {
            cout << i + 2 << endl;
            return;
        }
    }

    if (s[0] == '1') {
        cout << 1 << endl;
        return;
    }
    if (s.back() == '1') {
        cout << n - 1 << endl;
        return;
    }

    cout << n << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--) solve();
    return 0;
}