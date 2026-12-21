#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int Mod = 998244353;
int main () {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

    int T; cin >> T;

    while (T--) {
        string a, b; cin >> a >> b;
        map<int, int> mpa, mpb;
        for (char c : a) mpa[c - 'a']++;
        for (char c : b) mpb[c - 'a']++;

        bool flag = true;

        for (int i = 0; i < 26; i++)
            if ((mpa[i] & 1) != (mpb[i] & 1)) {
                flag = false;
                break;
            }

        if (flag) cout << 1;
        else cout << 0;
    }
    return 0;
}
