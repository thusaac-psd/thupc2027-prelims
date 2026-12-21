#include <bits/stdc++.h>

using LL = long long;

#define NO do { std::cout << "NO\n"; return 0; } while (0)
int main_single(int cid) {
    int n;
    std::cin >> n;
    std::vector<LL> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    LL g = a[0];
    for (int i = 1; i < n; i++) g = std::__gcd(a[i], g);
    for (int i = 0; i < n; i++) a[i] /= g;
    bool ok = 1;
    std::vector<std::array<int, 2>> c(n);
    const auto split = [&](LL t) {
        int x = 0, y = 0;
        while (t % 2 == 0) {
            t /= 2;
            x++;
        }
        while (t % 3 == 0) {
            t /= 3;
            y++;
        }
        if (t > 1) ok = 0;
        return std::array<int, 2>{x, y};
    };
    for (int i = 0; i < n; i++) c[i] = split(a[i]);
    LL sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    auto tar = split(sum);
    if (!ok) NO;
    int h[80][80] = {}, u[80][80] = {};
    for (int i = 0; i < n; i++) h[c[i][0]][c[i][1]]++;
    u[tar[0]][tar[1]]++;
    int cnt = 0;
    std::vector<std::array<int, 4>> ops;
    for (int i = 79; i >= 0; i--) {
        for (int j = 79; j >= 0; j--) {
            while (h[i][j]) {
                if (u[i][j]) {
                    cnt++;
                    h[i][j]--;
                    u[i][j]--;
                }
                else {
                    bool flag = 0;
                    for (int k = j + 1; k <= 79; k++) {
                        if (u[i][k]) {
                            ops.push_back({1, 3, i, k - 1});
                            u[i][k]--;
                            u[i][k - 1] += 3;
                            flag = 1;
                            break;
                        }
                    }
                    if (!flag) NO;
                }
            }
        }
        if (i > 0) {
            for (int j = 79; j >= 0; j--) {
                if (u[i][j] * 2 > n) NO;
                if (u[i][j]) {
                    ops.push_back({u[i][j], 2, i - 1, j});
                    u[i - 1][j] += u[i][j] * 2;
                    u[i][j] = 0;
                }
            }
        }
    }
    if (cnt < n) NO;
    std::map<LL, std::vector<int>> map;
    for (int i = 0; i < n; i++) map[a[i]].push_back(i);
    std::reverse(ops.begin(), ops.end());
    std::cout << "YES\n";
    int ans = 0;
    for (int i = 0; i < ops.size(); i++) ans += ops[i][0];
    std::cout << ans << "\n";
    for (auto [w, o, i, j] : ops) {
        LL e = 1;
        for (int x = 0; x < i; x++) e *= 2;
        for (int y = 0; y < j; y++) e *= 3;
        auto &frm = map[e], &to = map[e * o];
        while (w--) {
            assert(frm.size() >= o);
            std::vector<int> vec(o);
            for (int x = 0; x < o; x++) {
                vec[x] = frm.back();
                frm.pop_back();
            }
            std::sort(vec.begin(), vec.end());
            std::cout << o;
            for (int x = 0; x < o; x++) std::cout << " " << vec[x] + 1;
            std::cout << "\n";
            to.push_back(vec[0]);
        }
    }
    return 0;
}
#undef NO

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    int T;
    std::cin >> T;
    for (int cid = 1; cid <= T; cid++) main_single(cid);
    return 0;
}