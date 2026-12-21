#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;

constexpr int MAXN = 2e5 + 5;
// constexpr ll MOD = 1e9 + 7;
// constexpr ll MOD = 998244353;
// constexpr ld EPS = 1e-12;
// constexpr double PI = acos(-1.0);

int count(string &s) {
    int mask = 0;
    for (auto c : s) mask ^= (1 << (c - 'a'));
    return mask;
}

void solve() {
    string A, B;
    cin >> A >> B;
    cout << (count(A) == count(B)) ? "1\n" : "0\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    // T = 1;
    while (T--) solve();
}
