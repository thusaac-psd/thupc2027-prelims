#include <bits/stdc++.h>

using namespace std;

void solve() {
    string A, B;
    cin >> A >> B;

    vector<int> tot(30);

    for (int c : A) tot[c - 'a'] ^= 1;
    for (int c : B) tot[c - 'a'] ^= 1;

    int flag = 1;
    for (int i = 0; i < 26; ++ i) flag &= !tot[i];
    cout << flag;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T;
    cin >> T;
    while(T --) solve();
}