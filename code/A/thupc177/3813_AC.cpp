#include <bits/stdc++.h>
#define FL(i, a, b) for (int i = (a); i <= (b); ++i)
#define FR(i, a, b) for (int i = (a); i >= (b); --i)
#define fi first
#define se second
#define eb emplace_back
#define Sz(v) ((int)(v).size())
using namespace std;
typedef long long ll;
const int N = 1e6 + 10;
int la, lb, cnt[26];
char a[N], b[N];
void Solve() {
    scanf("%s %s", a + 1, b + 1);
    la = strlen(a + 1), lb = strlen(b + 1);
    FL(i, 0, 25) cnt[i] = 0;
    FL(i, 1, la) cnt[a[i] - 'a'] ^= 1;
    FL(i, 1, lb) cnt[b[i] - 'a'] ^= 1;
    FL(i, 0, 25) if (cnt[i]) {
        putchar('0'); return;
    }
    putchar('1');
}
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        Solve();
    }
    return 0;
}