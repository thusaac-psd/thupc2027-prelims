#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using ld = long double;

#ifndef ONLINE_JUDGE
#define LOCAL
#endif

#define MULTI_TEST

#ifdef LOCAL
template <class... Args>
void debug_out(const Args&... args) {
    ((cerr << args << ", "), ...);
}
#define debug(...)                             \
    do {                                       \
        cerr << "[" << #__VA_ARGS__ << "] = "; \
        debug_out(__VA_ARGS__);                \
        cerr << "\n";                          \
    } while (0)
#else
#define debug(...) ((void)0)
#endif

auto check(string s) {
    ll res = 0;
    for (char c : s) res ^= 1 << (c - 'a');
    return res;
}

void solve() {
    string a, b;
    cin >> a >> b;

    cout << (check(a) == check(b));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(12);
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);

    int T = 1;
#ifdef MULTI_TEST
    cin >> T;
#endif
    while (T--) solve();
    return 0;
}