#include <bits/stdc++.h>
using namespace std;
int vh[256], v[256];
int main() {
    int T;
    cin >> T;
    while (T--) {
        string a, b;
        cin >> a >> b;
        memset(vh, 0, sizeof(vh));
        memset(v, 0, sizeof(v));
        for (int i = 0; i < a.size(); ++i) {
            vh[a[i]]++; vh[a[i]] %= 2;
        }
        for (int i = 0; i < b.size(); ++i) {
            v[b[i]]++; v[b[i]] %= 2;
        }
        int f1 = 0, f2 = 0;
        for (int i = 0; i < a.size(); ++i)
            if (vh[a[i]]) f1 = 1;
        for (int i = 0; i < b.size(); ++i)
            if (v[b[i]]) f2 = 1;
        if (f1 + f2 == 2) {
            bool flag = 1;
            for (int i = 'a'; i <= 'z'; ++i)
                if (vh[i] != v[i]) flag = 0;
            cout << flag;
        } else if (f1 + f2 == 1) {
            cout << 0;
        } else {
            cout << 1;
        }
    }
    return 0;
}