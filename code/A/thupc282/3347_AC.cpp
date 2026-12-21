#include <bits/stdc++.h>

using namespace std;

inline void solve() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    a = " " + a;
    b = " " + b;

    array<int, 30> sa, sb;
    fill(sa.begin(), sa.end(), 0);
    fill(sb.begin(), sb.end(), 0);
    for (int i = 1; i <= n; i++) {
        sa[a[i] - 'a']++;
    }
    for (int i = 1; i <= m; i++) {
        sb[b[i] - 'a']++;
    }

    for (int i = 0; i < 26; i++) {
        if ((sa[i] & 1) != (sb[i] & 1)) {
            printf("0");
            return;
        }
    }

    printf("1");
}

int main() {
    // #ifndef ONLINE_JUDGE
    //     freopen("1.in", "r", stdin);
    // #endif
    int test;
    scanf("%d", &test);

    for (; test--; ) solve();
    return 0;
}