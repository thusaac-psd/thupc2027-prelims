#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>
#define fileio(x) freopen(#x ".in", "r", stdin), freopen(#x ".out", "w", stdout)
#define mems(x, v) memset(x, v, sizeof(x));
using namespace std;
namespace BaoTx {
using ll = long long;
using pii = pair<int, int>;
void main() {
    int n;
    cin >> n;
    int b = n / 2;
    int m = n - b;
    cout << m << endl;
    for (int i = 1; i + b - 1 <= n - 1; i++) cout << i << " " << i + b - 1 << endl;
    char c;
    cin >> c;
    if (c == '0') {
        for (int i = 2; i <= m; i++) {
            cin >> c;
            if (c == '1') {
                cout << i + b - 1;
                return;
            }
        }
        cout << n;
        return;
    }
    for (int i = 2; i <= m; i++) {
        cin >> c;
        if (c == '0') {
            cout << i - 1;
            return;
        }
    }
    cout << b;
}
}  // namespace BaoTx
int main() {
    // fileio();
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    BaoTx::main();
    return 0;
}