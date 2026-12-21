#include <bits/stdc++.h>
using namespace std;
mt19937 Rand(665431);
#define int long long
#define endl '\n'

const int N = 5e5 + 10;

int c1[26],c2[26];
string s,t;

void solve(){
    cin >> s >> t;
    for (int i = 0 ; i < 26 ; i++) c1[i] = c2[i] = 0;
    for (auto i : s) c1[i - 'a']++;
    for (auto i : t) c2[i - 'a']++;
    for (int i = 0 ; i < 26 ; i++){
        int c = abs(c1[i] - c2[i]);
        if (c & 1) return cout << "0",void();
    }
    cout << "1";
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int T = 1; cin >> T;
    while (T--) solve();
    return 0;
}