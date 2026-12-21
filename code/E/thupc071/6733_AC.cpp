#include <bits/stdc++.h>
#define int long long
#define gc getchar
#define rep(i, a, b) for(int i=a; i<=b; i++)
const int N = 2e5 + 10;

using namespace std;

string s;

signed main(){
    // freopen("x.in", "r", stdin);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n; cin >> n;
    int m = (n+1) /2, l = 0, r = 0;
    cout << m << '\n';
    rep(i, 1, m) cout << i << ' ' << i+m-1 << '\n';
    cout.flush();
    cin >> s; s = ' ' + s;
    rep(i, 1, m) if(s[i] == '1') if(l) r = i; else l = r =i;
    if(l) cout << l+r-1; else cout << n;
    cout.flush();
}

// python3 ito_testing_tool.py --quiet x.in ./e