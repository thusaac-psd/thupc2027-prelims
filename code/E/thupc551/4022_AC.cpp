#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int cov[N];
int main() {
    ios::sync_with_stdio(false) ; cin.tie(0) ;
    int n ; cin >> n;int m = (n + 1) / 2;
    cout << m << '\n' ;
    int l= n / 2;
    for(int i = 1;i <= m ;i++) cout << i <<' ' << i + l - 1 << endl ;
    string s;cin >> s;
    int ql = 1 , qr = n;
    for(int i = 1;i <= m ; i++) {
        int lp = i , rp = i + l - 1;
        if(s[i - 1] == '0') {
            cov[lp]++ , cov[rp + 1] --;
        }
        else {
            ql = max(ql , lp) ;
            qr = min(qr , rp) ;
        }
    }
    for(int i = 1;i <= n;i++) cov[i] += cov[i - 1];
    for(int i = ql ; i <= qr;i++) {
        if(cov[i] == 0) {
            cout << i << endl ;
            return 0;
        }
    }
    assert(0) ;
}