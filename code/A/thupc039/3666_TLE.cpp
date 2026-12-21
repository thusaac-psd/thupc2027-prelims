#include <bits/stdc++.h>
using namespace std;

const int N = 1000000;

string a, b;
int cnta[150], cntb[N + 10];

void work() {
    cin >> a >> b;
    memset(cnta, 0, sizeof(cnta)), memset(cntb, 0, sizeof(cntb));
    for (int i = 0; i < a.size(); ++i) ++cnta[a[i]];
    for (int i = 0; i < b.size(); ++i) ++cntb[b[i]];
    for (char ch = 'a'; ch <= 'z'; ++ch) {
        if (cnta[ch] % 2 != cntb[ch] % 2) {cout << 0; return;}
    }
    cout << 1;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> T; while (T--) work();
    return 0;
}