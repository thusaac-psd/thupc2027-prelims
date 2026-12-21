#include <bits/stdc++.h>
using namespace std;
long long n;
int main() {
    cin >> n;
    long long m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1; i < m; i++) {
        cout << i + 1 << " " << m + i << endl;
    }
    cout << m + 1 << " " << n << endl;
    string res = "";
    cin >> res;
    bool flag1 = true, flag2 = true;
    for (int i = 0; i < res.size(); i++) {
        if (res[i] != '0')
            flag1 = false;
        if (res[i] != '1')
            flag2 = false;
    }
    if (flag1) {
        cout << 1 << endl;
        return 0;
    }
    if (flag2) {
        cout << m + 1 << endl;
        return 0;
    }
    if (res[0] == '0') {
        long long lst = 0;
        for (int i = 0; i < res.size(); i++) {
            lst = i - 1;
            if (res[i] != '0') {
                break;
            }
        }
        cout << m + 1 + lst + 1;
        return 0;
    }
    if (res[0] == '1') {
        long long lst = 0;
        for (int i = 0; i < res.size(); i++) {
            lst = i - 1;
            if (res[i] != '1') {
                break;
            }
        }
        cout << lst + 1 + 1;
        return 0;
    }
    return 0;
}