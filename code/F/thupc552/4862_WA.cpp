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

using tiii = tuple<int, int, int>;
using till = tuple<int, int, int64_t>;

int64_t a[maxn];

till split(int64_t v) {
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

    vector<tiii> ans;
    priority_queue<tiii, vector<tiii>, greater<tiii>> que;
    for (int i = 1; i <= n; i++) {
        auto [p2, p3, pr] = split(a[i]);
        if (pr != sumr) return cout << "No" << endl, void();
        que.emplace(p2, p3, i);
    }
    while (que.size() > 1) {
        auto [a2, a3, x] = que.top();
        que.pop();

        queue<int> pos;
        pos.push(x);
        while (!que.empty() && get<0>(que.top()) == a2 && get<1>(que.top()) == a3) pos.push(get<2>(que.top())), que.pop();

        auto group = [&](int s) -> void {
            int x = pos.front();
            pos.pop();
            int y = pos.front();
            pos.pop();
            if (s == 2)
                ans.emplace_back(x, y, 0), que.emplace(a2 + 1, a3, x);
            else {
                int z = pos.front();
                pos.pop();
                ans.emplace_back(x, y, z), que.emplace(a2, a3 + 1, x);
            }
        };

        if (a3 == sum3)
            while (pos.size() >= 2) group(2);
        else {
            while (pos.size() > 4) group(3);
            if (pos.size() == 4) group(2);
            if (pos.size() == 3) group(3);
            if (pos.size() == 2) group(2);
        }
        if (pos.size() == 1) return cout << "No" << endl, void();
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
