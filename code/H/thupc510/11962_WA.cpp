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

const int N = 2000100;

int n;
i64 t[N];

std::vector<std::vector<int>> G;

i64 a[N], b[N];
i64 f[N];

void dfs(int u, int fu) {
    std::vector<i64> sa, sb;
    int s = 0;

    for (int v : G[u]) {
        if (v == fu) {
            continue;
        }
        dfs(v, u);
        sa.push_back(a[v]);
        sb.push_back(b[v]);
        f[u] += f[v];
        s ++;
    }

    std::sort(sa.begin(), sa.end(), std::greater<>());
    std::sort(sb.begin(), sb.end(), std::greater<>());

    for (int i = s - 1; i >= 1; i --) {
        i64 xa = sa[i] - (i == s - 1 ? 0 : sa[i + 1]);
        i64 xb = sb[i] - (i == s - 1 ? 0 : sb[i + 1]);
        f[u] -= xa * i;
        f[u] -= xb * i;
    }

    i64 cur = t[u];
    if (s > 1) {
        cur += sa[1], a[u] = sa[1];
        cur -= sb[1], b[u] = sb[1];
    }
    cur = -cur; // 还需要多少

    i64 nl = 0, nr = 0;
    if (s >= 1) {
        nl = sb[0] - (s == 1 ? 0 : sb[1]);
        nr = sa[0] - (s == 1 ? 0 : sa[1]);
    }

    if (cur < 0) {
        if (cur < -nl) {
            f[u] += -nl - cur;
            b[u] += -cur;
        } else {
            b[u] += nl;
            a[u] += nl + cur;
        }
    } else {
        if (cur > nr) {
            f[u] += cur - nr;
            a[u] += cur;
        } else {
            a[u] += nr;
            b[u] += nr - cur;
        }
    }
}

void work() {
    std::cin >> n;

    for (int i = 1; i <= n; i ++) {
        std::cin >> t[i];
    }

    G.assign(n + 1, {});
    for (int i = 1; i < n; i ++) {
        int x, y;
        std::cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }

    for (int i = 1; i <= n; i ++) {
        a[i] = b[i] = f[i] = 0;
    }

    dfs(1, 0);
    std::cout << f[1] << '\n';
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
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
*/