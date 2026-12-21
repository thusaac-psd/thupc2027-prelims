#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vec;
constexpr int N = 1000005;

int main() {
    int n;
    cin >> n;
    cout << (n + 1) / 2 << endl;
    cout.flush();
    int d = (n + 1) / 2;
    for (int i = 1; i <= d; i++) {
        cout << i << ' ' << i + d - 1 << '\n';
        cout.flush();
    }
    string a;
    cin >> a;
    a = '0' + a;
    if (a[1] == '0') {
        int p = 1;
        while (p + 1 < a.size() && a[p + 1] == '0') ++p;
        cout << d + p << '\n';
    } else {
        int p = 1;
        while (p + 1 < a.size() && a[p + 1] == '1') ++p;
        cout << p << '\n';
    }
    cout.flush();
    return 0;
}