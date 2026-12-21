#include <bits/stdc++.h>
using namespace std;

template <typename T> inline bool ckmx(T &x, T y){return (x < y) ? (x = y, 1) : 0;}
template <typename T> inline bool ckmn(T &x, T y){return (x > y) ? (x = y, 1) : 0;}
typedef long long ll;

// const int N = ;

string a, b;
bool cnta[26], cntb[26];

void solve(){
    cin >> a >> b;
    for(int c = 0; c < 26; c++) cnta[c] = cntb[c] = 0;
    for(auto c : a)
        cnta[c - 'a'] ^= 1;
    for(auto c : b)
        cntb[c - 'a'] ^= 1;
    bool ans = 1;
    for(int c = 0; c < 26; c++)
        ans &= cnta[c] == cntb[c];
    cout << ans;
}

int main(){
    cin.tie(nullptr) -> sync_with_stdio(0);
    int T = 1;
    cin >> T;
    while(T--){
        solve();
    }
    return 0;
}