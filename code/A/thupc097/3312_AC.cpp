#include <bits/stdc++.h>
#define int long long
using namespace std;

using i32 = int32_t;
using i64 = int64_t;
using ui32 = uint32_t;
using ui64 = uint64_t;

namespace strdp {
    string s, t;
    int cnt1[130], cnt2[130];
    void main() {
        memset(cnt1, 0, sizeof cnt1);
        memset(cnt2, 0, sizeof cnt2);
        cin >> s >> t;
        for (char ch : s) cnt1[ch]++;
        for (char ch : t) cnt2[ch]++;
        for (int i = 0; i < 130; i++) {
            if (cnt1[i] % 2 != cnt2[i] % 2) {
                cout << "0";
                return;
            }
        }
        cout << "1";
    }
}

i32 main() {

    int t = 1;
    cin >> t;

    while (t--) strdp::main();
    return 0;
}