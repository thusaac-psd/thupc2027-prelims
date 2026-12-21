#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
constexpr int maxn = 1e5 + 5;
// mt19937_64 eng(random_device{}());
mt19937_64 eng(1213);
int n;
vector<pair<int, int>> query;
ull hsh[maxn];
char s[maxn];
int main() {
    scanf("%d", &n);
    if (n == 2) {
        query.emplace_back(1, 1);
    } else if (n % 2 == 0) {
        query.emplace_back(1, 2);
        for (int i = 2; i + 2 < n; i += 2) {
            query.emplace_back(i, i + 2);
        }
        query.emplace_back(n - 2, n - 1);
    } else {
        query.emplace_back(1, 2);
        for (int i = 2; i + 2 < n; i += 2) {
            query.emplace_back(i, i + 2);
        }
        query.emplace_back(n - 1, n);
    }
    printf("%d\n", (int)query.size());
    for (auto [u, v] : query) printf("%d %d\n", u, v);
    fflush(stdout);
    ull tar = 0ull;
    scanf("%s", s);
    for (int i = 0; i < (int)query.size(); ++i) {
        ull cur = eng();
        hsh[query[i].first] ^= cur;
        hsh[query[i].second + 1] ^= cur;
        if (s[i] & 1) tar ^= cur;
    }
    for (int i = 1; i <= n; ++i) {
        hsh[i] ^= hsh[i - 1];
        if (hsh[i] == tar) {
            printf("%d\n", i);
            fflush(stdout);
            return 0;
        }
    }
    assert(0);
    return 0;
}