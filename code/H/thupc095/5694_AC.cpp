#include <bits/stdc++.h>
#define ll long long 
#define fi first
#define se second

using namespace std;
const int N = 2e6+5; 
int n, a[N]; 
vector <int> e[N]; 
ll d1[N], d2[N], ans; 

void chk (pair <ll, int> &a, pair <ll, int> &b, pair <ll, int> k) {
    if (k > a) b = a, a = k;
    else if (k > b) b = k; 
}

void dfs (int p, int fa) {
    d1[p] = max(-a[p], 0); d2[p] = 0; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        dfs(i, p); 
        d1[p] = max(d1[p], d1[i]+max(a[i]-a[p], 0));
        d2[p] = max(d2[p], d2[i]+max(a[p]-a[i], 0)); 
    }
    pair <ll, int> d10 = {0, 0}, d11 = {0, 0}, d20 = {0, 0}, d21 = {0, 0}; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        chk(d10, d11, {d1[i]+max(a[i]-a[p], 0), i}); 
        chk(d20, d21, {d2[i]+max(a[p]-a[i], 0), i}); 
    }
    if (d10.se == d20.se) {
        ans = max({ans, d11.fi+d20.fi, d10.fi+d21.fi}); 
    }
    else {
        ans = max(ans, d10.fi+d20.fi); 
    }

}

void solve () {
    cin >> n; ans = 0; 
    for (int i = 1;i <= n;i++) cin >> a[i], e[i].clear(); 
    for (int i = 1;i < n;i++) {
        int x, y; cin >> x >> y; 
        e[x].push_back(y); e[y].push_back(x); 
    }
    dfs(1, 0); 
    ans = max({ans, d1[1], d2[1]}); 
    for (int i = 1;i <= n;i++) a[i] = -a[i]; 
    dfs(1, 0); 
    ans = max({ans, d1[1], d2[1]}); 
    cout << ans << "\n"; 
}

int main () {
    ios::sync_with_stdio(0); 
    cin.tie(0); cout.tie(0); 
    int T; cin >> T;
    while (T--) solve(); 
    return 0; 
}