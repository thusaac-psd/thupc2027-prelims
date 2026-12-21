#include <bits/stdc++.h>
using namespace std;

const int N = 2e6 + 5;

string a, b;
int a_have[N], b_have[N], n;

int main() {
    cin >> n;
    while (n--) {
        memset(a_have, 0, sizeof(a_have));
        memset(b_have, 0, sizeof(b_have));
        cin >> a >> b;
        for (int i = 0; i < a.size(); ++i) a_have[a[i] - 'a']++;
        for (int i = 0; i < b.size(); ++i) b_have[b[i] - 'a']++;
        bool ju = 1;
        for (int i = 0; i < 26; ++i) {
            if (a_have[i] % 2 != b_have[i] % 2) {
                ju = 0;
                break;
            }
        }
        if (!ju) cout << 0;
        else cout << 1;
    }
    return 0;
}
