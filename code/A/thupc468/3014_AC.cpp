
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
    string s, t;
    cin >> s >> t;
    if (s.size() % 2 != t.size() % 2) {
        cout << 0;
        return;
    }

    vector<int> cnt(30);
    for (auto x : s) {
        cnt[x - 'a'] ^= 1;
    }
    for (auto x : t) {
        cnt[x - 'a'] ^= 1;
    }

    for (int i = 0; i < 26; i++) {
        if (cnt[i]) {
            cout << 0;
            return;
        }
    }
    
    cout << 1;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) solve();
    return 0;
}