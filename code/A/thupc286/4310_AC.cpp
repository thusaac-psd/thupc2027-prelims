#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        string a, b;
        cin >> a >> b;
        int pa = 0, pb = 0;
        for (char c : a) pa ^= (1 << (c - 'a'));
        for (char c : b) pb ^= (1 << (c - 'a'));
        cout << (pa == pb ? "1" : "0");
    }
    return 0;
}