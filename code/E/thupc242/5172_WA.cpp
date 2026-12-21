#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

int n, m;
vector<pii> que;

void Solve(int l, int r, bool tp) {
    if (l >= r) return ;
    int mid = (l + r) >> 1;
    if (!tp) que.push_back({l, mid});
    if (mid + 1 == r) Solve(l, mid, 0);
    else {
        int x = (l + mid) >> 1, y = (mid + 1 + r) >> 1;
        que.push_back({x + 1, y});
        Solve(l, mid, 1), Solve(mid + 1, r, 1);
    }
}

int main() {
    cin >> n, Solve(1, n, 0);
    cout << (m = que.size()) << endl;
    for (auto [l, r] : que) cout << l << ' ' << r << endl;
    string s; cin >> s;

    int l = 1, r = n;
    for (int i = 0; i < m; i++) {
        auto [L, R] = que[i];
        if (s[i] == '1') l = max(l, L), r = min(r, R);
        else if (L <= l && l <= R) l = max(l, R + 1);
        else if (L <= r && r <= R) r = min(r, L - 1);
    }
    cout << l << endl;
    return 0;
}