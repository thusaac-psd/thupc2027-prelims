#include <bits/stdc++.h>

using namespace std;

vector<pair<int, int>> q;
char p[100001];
int n;

void dfs1(int l, int r) {
    if (l == r) return;
    if (l + 1 == r) {
        q.emplace_back(r, r);
        return;
    }
    if (l + 2 == r) {
        q.emplace_back(l + 1, l + 1);
        q.emplace_back(r, r);
        return;
    }
    q.emplace_back(l + 1, r - 1);
    q.emplace_back(l + 2, r);
    dfs1(l + 2, r - 1);
}

int dfs2(int x, int l, int r) {
    if (l == r) return l;
    if (l + 1 == r) return p[x] ? r : l;
    if (l + 2 == r) return p[x] ? l + 1 : p[x + 1] ? r : l;
    return p[x] ? p[x + 1] ? dfs2(x + 2, l + 2, r - 1) : l + 1 : p[x + 1] ? r : l;
}

int main() {
    scanf("%d", &n);
    dfs1(1, n);
    printf("%d\n", q.size());
    for (auto [l, r] : q) printf("%d %d\n", l, r);
    fflush(stdout);
    scanf("%s", p);
    for (int i = 0; p[i]; ++i) p[i] -= '0';
    printf("%d\n", dfs2(0, 1, n));
    return 0;
}