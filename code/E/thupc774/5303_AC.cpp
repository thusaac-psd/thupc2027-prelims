#include<bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    cout << (n + 1) / 2 << endl;
    for (int i = 1; i <= (n + 1) / 2; i++) {
        cout << i << " " << i + n / 2 - 1 << endl;
    }
    cout.flush();
    string st;
    cin >> st;
    int ans = 0;
    for (int i = 0; i < st.length(); i++) {
        ans += (st[i] == '1');
    }
    if (st[0] == '0') {
        ans = n - ans;
    }
    cout << ans << endl;
    return 0;
}