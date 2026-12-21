/**
 * @file F.cpp
 * @author Macesuted (i@macesuted.moe)
 * @date 2026-12-13
 *
 * @copyright Copyright (c) 2026
 *
 */

#include <bits/stdc++.h>
using namespace std;

#ifndef LOCAL
#define endl '\n'
#endif

bool mem1;

#define maxn 200005

using pii = pair<int, int>;
using tiii = tuple<int, int, int>;
using tiil = tuple<int, int, int64_t>;

int64_t a[maxn];

tiil split(int64_t v) {
    int p2 = 0, p3 = 0;
    while (v % 2 == 0) p2++, v /= 2;
    while (v % 3 == 0) p3++, v /= 3;
    return {p2, p3, v};
}

void solve(void) {
    int n;
    cin >> n;
    int64_t sum = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], sum += a[i];

    auto [sum2, sum3, sumr] = split(sum);

    vector<vector<queue<int>>> rec(sum2 + 1, vector<queue<int>>(sum3 + 1));

    vector<tiii> ans;
    priority_queue<tiii, vector<tiii>, greater<tiii>> que;
    for (int i = 1; i <= n; i++) {
        auto [p2, p3, pr] = split(a[i]);
        if (pr != sumr) return cout << "No" << endl, void();
        rec[p2][p3].push(i);
    }

    auto group = [&](int p2, int p3, int s) -> void {
        int x = rec[p2][p3].front();
        rec[p2][p3].pop();
        int y = rec[p2][p3].front();
        rec[p2][p3].pop();
        if (s == 2)
            ans.emplace_back(x, y, 0), rec[p2 + 1][p3].push(min(x, y));
        else {
            int z = rec[p2][p3].front();
            rec[p2][p3].pop();
            ans.emplace_back(x, y, z), rec[p2][p3 + 1].push(min({x, y, z}));
        }
        return;
    };

    for (int p2 = 0; p2 <= sum2; p2++) {
        for (int p3 = 0; p3 <= sum3; p3++)
            if (p2 == sum2 && p3 == sum3)
                break;
            else if (p2 == sum2) {
                while (rec[p2][p3].size() >= 3) group(p2, p3, 3);
                if (!rec[p2][p3].empty()) return cout << "No" << endl, void();
            } else if (p3 == sum3) {
                while (rec[p2][p3].size() >= 2) group(p2, p3, 2);
                if (!rec[p2][p3].empty()) return cout << "No" << endl, void();
            } else {
                if (rec[p2][p3].size() == 1) {
                    int64_t need = 6;
                    priority_queue<pii, vector<pii>, greater<pii>> que;
                    vector<size_t> cnt(p3);
                    for (int p = p3 - 1; p >= 0 && need; p--, need *= 3)
                        while (cnt[p] < rec[p2][p].size()) cnt[p] += 6, need -= 6;
                    if (need) return cout << "No" << endl, void();
                    for (int p = 0; p < p3; p++)
                        while (cnt[p]) group(p2, p, 3), group(p2, p, 3), cnt[p] -= 6;
                }

                if (rec[p2][p3].size() % 6 == 1) group(p2, p3, 3);
                if (rec[p2][p3].size() % 6 == 5) group(p2, p3, 3);
                if (rec[p2][p3].size() % 6 == 4) group(p2, p3, 2);
                if (rec[p2][p3].size() % 6 == 3) group(p2, p3, 3);
                if (rec[p2][p3].size() % 6 == 2) group(p2, p3, 2);
            }

        if (p2 < sum2)
            for (int p3 = 0; p3 <= sum3; p3++)
                while (!rec[p2][p3].empty()) group(p2, p3, 2);
    }

    cout << "Yes" << endl;
    cout << ans.size() << endl;
    for (auto [x, y, z] : ans)
        if (z)
            cout << 3 << ' ' << x << ' ' << y << ' ' << z << endl;
        else
            cout << 2 << ' ' << x << ' ' << y << endl;

    return;
}

bool mem2;

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
#ifdef LOCAL
    cerr << "Memory Cost: " << abs(&mem1 - &mem2) / 1024. / 1024. << "MB" << endl;
#endif

    int _ = 1;
    cin >> _;
    while (_--) solve();

#ifdef LOCAL
    cerr << "Time Cost: " << clock() * 1000. / CLOCKS_PER_SEC << "MS" << endl;
#endif
    return 0;
}
