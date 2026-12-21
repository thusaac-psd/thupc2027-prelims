/**
 * @file E.cpp
 * @author Macesuted (i@macesuted.moe)
 * @date 2026-12-13
 *
 * @copyright Copyright (c) 2026
 *
 */

#include <bits/stdc++.h>
using namespace std;

bool mem1;

void solve(void) {
    int n;
    cin >> n;

    cout << (n + 1) / 2 << endl;
    cout << 1 << ' ' << (n + 1) / 2 << endl;
    for (int i = 2; i <= (n + 1) / 2; i++) cout << i << ' ' << n - i + 1 << endl;

    string s;
    cin >> s;

    size_t p = 1;
    while (p < s.size() && s[p] == '1') p++;
    int ans = p;
    if (s[0] == '0') ans = n + 1 - ans;
    cout << ans << endl;

    return;
}

bool mem2;

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
#ifdef LOCAL
    cerr << "Memory Cost: " << abs(&mem1 - &mem2) / 1024. / 1024. << "MB" << endl;
#endif

    int _ = 1;
    while (_--) solve();

#ifdef LOCAL
    cerr << "Time Cost: " << clock() * 1000. / CLOCKS_PER_SEC << "MS" << endl;
#endif
    return 0;
}
