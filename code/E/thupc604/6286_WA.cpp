#include <bits/stdc++.h>
#define int long long
using namespace std;

const int kMaxN = 1e6 + 5;

mt19937 rnd(time(0));

int n, a[kMaxN], hs[kMaxN];

void solve() {
    cin >> n;
    cout << (n + 1) / 2 << endl;
    for(int i = 1; i <= (n + 1) / 2;i++) {
        cout << i + 1 << " " << i + n / 2 << endl;
        hs[i] = (1 << i);
    }
    for(int i = 2; i <= (n + 1) / 2 + 1; i++) {
        a[i] = a[i - 1] ^ hs[i - 1];
    }
    for(int i = (n + 1) / 2 + 2, j = 1; i <= n; i++, j++) {
        a[i] = a[i - 1] ^ hs[j];
    }
    string res;
    cin >> res;
    int tjc = 0;
    for(int i = 1; i <= (n + 1) / 2; i++) {
        if(res[i]) tjc ^= hs[i];
    }
    for(int i = 1; i <= n; i++) {
        if(tjc == a[i]) return cout << i << endl, void();
    } 
}

signed main() {
    // freopen(".in", "r", stdin);
    solve();
    return 0;
}
