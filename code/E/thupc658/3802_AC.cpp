#include <bits/stdc++.h>
using namespace std;
constexpr int MAXN = 1e5 + 10;
int n, cnt[MAXN], ban[MAXN];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    int len = (n + 1) / 2;
    vector<pair<int, int>> vec;
    for (int i = n & 1 ? 1 : 2; i + len - 1 <= n; ++i) {
        vec.emplace_back(i, i + len - 1);
    }
    cout << vec.size() << "\n";
    for (auto [l, r] : vec) cout << l << " " << r << "\n";
    cout << flush;
    string str;
    cin >> str;
    int tar = 0;
    for (int i = 0; i < (int)vec.size(); ++i) {
        auto [l, r] = vec[i];
        if (str[i] == '1') {
            ++cnt[l];
            --cnt[r + 1];
            ++tar;
        } else {
            ++ban[l];
            --ban[r + 1];
        }
    }
    for (int i = 2; i <= n; ++i) {
        cnt[i] += cnt[i - 1];
        ban[i] += ban[i - 1];
    }
    for (int i = 1; i <= n; ++i) {
        if (!ban[i] && cnt[i] == tar) {
            cout << i << endl;
            break;
        }
    }
    return 0;
}