#include<bits/stdc++.h>
#define ll long long
#define rep(i, X, Y) for(int i = (X); i <= (Y); i++)
#define For(i, X, Y) for(int i = (X); i < (Y); i++)
#define per(i, X, Y) for(int i = (X); i >= (Y); i--)
#define FIO(X) freopen(#X".in", "r", stdin); freopen(#X".out", "w", stdout);
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back
#define ALL(x) x.begin(), x.end()
using namespace std;

int n;

int main() {
    // ios::sync_with_stdio(false); cin.tie(NULL);
    cin >> n;
    int m = (n + 1) >> 1;
    cout << m << '\n'; cout.flush();
    rep(i, 1, m) {
        cout << i << ' ' << i + (n - m) - 1 << '\n'; cout.flush();
    }
    string s; cin >> s;
    // if(s[0] == '1') {
    //     rep(i, 1, n) {
    //         if(i == n || s[i] == '0') {
    //             cout << i; cout.flush(); return 0;
    //         }
    //     }
    // } else 
	int cnt = 0;
    for(int i = 1; i <= (int)s.size(); ++i) cnt += (s[i - 1] == 1);
    if(cnt == 0) {
        cout << n << '\n';
        cout.flush();
        return 0;
    }
    if(s[m - 1] == '1') {
        rep(i, 1, m) {
            if(s[i - 1] == '1') {
                cout << i + (n - m) - 1; cout.flush(); return 0;
            }
        }
    } else {
        rep(i, 1, m - 1) {
            if(s[i] == '0') {
                cout << i; cout.flush(); return 0;
            }
        }
    }
    return 0;
}