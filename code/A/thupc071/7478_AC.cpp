#include <bits/stdc++.h>
#define int long long
#define gc getchar
#define rep(i, a, b) for(int i=a; i<=b; i++)
const int N = 1e6 + 10;

using namespace std;

string a, b;
int ca, cb;

signed main(){
    // freopen("x.in", "r", stdin);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--){
        cin >> a >> b; ca = 0, cb = 0;
        for(char c: a) ca ^= (1<<(c-'a'));
        for(char c: b) cb ^= (1<<(c-'a'));
        cout << (ca == cb)? 1: 0;
    }
}