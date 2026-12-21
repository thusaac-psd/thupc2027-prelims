#include<bits/stdc++.h>
using namespace std;
#define IOS ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr)
int a[26], b[26];
string A, B;
int main() {
    IOS;
    int T; cin >> T;
    while (T--) {
        cin >> A >> B;
        for (int i = 0; i < 26; ++i) a[i] = b[i] = 0;
        for (char c : A) ++a[c - 'a'];
        for (char c : B) ++b[c - 'a'];
        bool f = true;
        for (int i = 0; i < 26; ++i) f &= ((a[i] & 1) == (b[i] & 1));
        cout << f;
    }
    cout << '\n';
    return 0;
}