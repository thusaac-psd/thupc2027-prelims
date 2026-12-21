#include <bits/stdc++.h>

using i64 = long long;

#define debug(a) std::cout << #a << '=' << (a) << ' '

template <class T>
inline void chmin(T &x, T y) {
    if (x > y) {
        x = y;
    }
}
template <class T>
inline void chmax(T &x, T y) {
    if (x < y) {
        x = y;
    }
}

const int N = 200100;
const int W = 60;

int n;
i64 a[N];

auto divide(i64 n) {
    i64 x = 0, y = 0;
    while (n % 3 == 0) {
        n /= 3, x ++;
    }
    while (n % 2 == 0) {
        n /= 2, y ++;
    }
    return std::array<i64, 3>{x, y, n};
}

std::array<i64, 3> d[N], t;
int tx, ty;

std::set<int> pos[W + 1][W + 1];
int get(int x, int y) {
    auto it = -- pos[x][y].end();
    int res = *it;
    pos[x][y].erase(it);
    return res;
}

std::vector<std::array<int, 4>> ans;

void op2(int x, int y, int cnt) {
    for (int i = 1; i <= cnt; i ++) {
        assert(pos[x][y].size() >= 2);
        int p2 = get(x, y);
        int p1 = get(x, y);
        ans.push_back({2, p1, p2, 0});
        pos[x][y + 1].insert(p1);
    }
}
void op3(int x, int y, int cnt) {
    for (int i = 1; i <= cnt; i ++) {
        assert(pos[x][y].size() >= 3);
        int p3 = get(x, y);
        int p2 = get(x, y);
        int p1 = get(x, y);
        ans.push_back({3, p1, p2, p3});
        pos[x + 1][y].insert(p1);
    }
}

i64 need[W + 1];

void work() {
    std::cin >> n;

    i64 sum = 0;
    for (int i = 1; i <= n; i ++) {
        std::cin >> a[i];
        sum += a[i];
        d[i] = divide(a[i]);
    }
    t = divide(sum);
    tx = t[0], ty = t[1];

    for (int i = 0; i <= W; i ++) {
        for (int j = 0; j <= W; j ++) {
            pos[i][j].clear();
        }
    }
    ans.clear();

    for (int i = 1; i <= n; i ++) {
        if (d[i][2] != t[2]) {
            std::cout << "no\n";
            return;
        }
        if (d[i][0] > t[0] || d[i][1] > t[1]) {
            std::cout << "no\n";
            return;
        }

        i64 x = d[i][0], y = d[i][1];
        pos[x][y].insert(i);
    }

    for (int y = 0; y < ty; y ++) {
        for (int x = tx; x >= 0; x --) {
            for (int i = 0; i < x; i ++) {
                need[i] = 0;
            }
            if (pos[x][y].size() & 1) {
                i64 w = 1;
                int ok = 0;
                for (int i = x - 1; i >= 0; i --) {
                    w *= 3;
                    if (pos[i][y].size() >= w) {
                        need[i] = w;
                        ok = 1;
                        break;
                    } else {
                        need[i] = pos[i][y].size();
                        w -= need[i];
                    }
                }
                if (!ok) {
                    std::cout << "no\n";
                    return;
                }
                for (int i = 0; i < x; i ++) {
                    need[i + 1] += need[i] / 3;
                    op3(i, y, need[i] / 3);
                }
            }
            op2(x, y, pos[x][y].size() / 2);
        }
    }
    for (int x = 0; x < tx; x ++) {
        if (pos[x][ty].size() % 3) {
            std::cout << "no\n";
            return;
        }
        op3(x, ty, pos[x][ty].size() / 3);
    }
    assert(pos[tx][ty].size() == 1);

    std::cout << "yes\n";
    std::cout << ans.size() << '\n';
    for (auto [d, p1, p2, p3] : ans) {
        if (d == 2) {
            std::cout << d << ' ' << p1 << ' ' << p2 << '\n';
        } else {
            std::cout << d << ' ' << p1 << ' ' << p2 << ' ' << p3 << '\n';
        }
    }
}

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    int T;
    std::cin >> T;

    while (T --) {
        work();
    }

    return 0;
}

/*
4
3
1 2 3
8
1 1 1 2 2 2 3 6
8
1 1 1 2 2 2 3 6
8
1 1 1 2 2 2 3 6
*/