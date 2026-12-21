#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

const int mod = 1e9 + 7;

int add(int x, int y) {
    return (x + y) % mod;
}

int mul(int x, int y) {
    return (1LL * x * y) % mod;
}

const int maxn = 2e3 + 5;

int ans = 0, k, n, root;
int FS[maxn], dep[maxn];
int a[maxn];
vector<int> T[maxn];
vector<int> path;

bool check(int x) {
    if (x == root || a[x] < a[root] || a[x] == a[root] && x < root) {
        return false;
    }
    return a[x] - a[root] == dep[x] + k;
}

bool isbad() {
    return k > 0 || (k % 2 != 0);
}

void dfsA(int x, int fa, int d, int f) {
    path.push_back(x);
    dep[x] = d;

    if (check(x)) {
        if (isbad()) {
            ans = add(ans, 1);
        } else if (k == 0) {
            ans = add(ans, f);
            f = add(f, f);
        } else {
            FS[path[d + (k / 2) + 1]] += 1;
        }
    }

    for (int &y : T[x]) {
        if (y != fa) {
            dfsA(y, x, d + 1, f);
        } else {
            swap(y, T[x][0]);
        }
    }
    path.pop_back();
}

void dfsB(int x, int f) {
    int st = (x == root ? 0 : 1);
    int m = T[x].size();
    vector<int> pre(m + 1);
    pre[st] = 1;
    for (int i = st; i < m; ++i) {
        pre[i + 1] = mul(pre[i], 1 + FS[T[x][i]]);
    }

    ans = add(ans, mul(f, add(pre[m], mod - 1)));
    int psf = 1;
    for (int i = m - 1; i >= st; --i) {
        int nxtf = mul(f, mul(pre[i], psf));
        dfsB(T[x][i], nxtf);
        psf = mul(psf, 1 + FS[T[x][i]]);
    }
}

int main() {
    int Tn;
    scanf("%d", &Tn);
    for (int _ = 0; _ < Tn; ++_) {
        scanf("%d %d", &n, &k);
        for (int i = 1; i <= n; ++i) {
            T[i].clear();
        }

        for (int i = 1; i < n; ++i) {
            int x, y;
            scanf("%d %d", &x, &y);
            T[x].push_back(y);
            T[y].push_back(x);
        }

        for (int i = 1; i <= n; ++i) {
            scanf("%d", &a[i]);
        }

        ans = n;
        for (root = 1; root <= n; ++root) {
            memset(FS, 0, sizeof(int) * (n + 1));
            dfsA(root, 0, 0, 1);
            if (!isbad() && k < 0) {
                dfsB(root, 1);
            }
        }
        printf("%d\n", ans);
    }

    return 0;
}

