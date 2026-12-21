#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

using i64 = long long;

const int maxn = 2e6 + 5;

int a[maxn];
i64 ans;
vector<int> T[maxn];

i64 dfs(int x, int fa) {
    i64 cur = abs(a[x]);
    ans = max(ans, 2 * cur);

    for (int y : T[x]) {
        if (y == fa) {
            continue;
        }

        i64 chd = dfs(y, x);
        ans = max(ans, cur + chd + abs(a[x] - a[y]));
        cur = max(cur, chd + abs(a[x] - a[y]));
    }

    return cur;
}

int main() {
    int Tn;
    scanf("%d", &Tn);
    for (int _ = 0; _ < Tn; ++_) {
        int n;
        scanf("%d", &n);
        for (int i = 1; i <= n; ++i) {
            T[i].clear();
        }

        for (int i = 1; i <= n; ++i) {
            scanf("%d", &a[i]);
        }

        for (int i = 1; i < n; ++i) {
            int x, y;
            scanf("%d %d", &x, &y);
            T[x].push_back(y);
            T[y].push_back(x);
        }

        ans = 0;
        dfs(1, 0);
        printf("%lld\n", ans / 2);
    }
    return 0;
}

