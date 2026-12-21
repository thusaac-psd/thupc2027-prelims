#include<bits/stdc++.h>
#define int  long long
#define ll long long
using namespace std;
const int N = 2e6 + 5;
int n, a[N];
vector<int>nbr[N];
int dp[N], f[N];

void dfs(int x, int fx) {
    // cerr << x << " ";
    int maxi = -(ll)1e18, cmaxi = -(ll)1e18;
    for(int i = 0; i < nbr[x].size(); ++i) {
        int v = nbr[x][i];
        if(v == fx) continue;
        dfs(v, x);

        int xa = dp[v] + max(0ll, a[v] - a[x]);
        int xb = f[v] - dp[v] - max(0ll, a[x] - a[v]);
        if(xa > maxi)
            cmaxi = maxi, maxi = xa;
        else if(xa > cmaxi)
            cmaxi = xa;
        if(xb > maxi)
            cmaxi = maxi, maxi = xb;
        else if(xb > cmaxi)
            cmaxi = xb;
    }
    dp[x] = max(maxi, max(0ll, -a[x]));
    int tmp = max(cmaxi, max(0ll, -a[x]));
    f[x] = max(0ll, maxi - tmp) + tmp * 2;
}

void solve() {
    cin >> n;
    // cerr << "[" << n << "]: \n";
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    // cerr << nbr[4].size() << " ";
    for(int i = 1; i <= n - 1; ++i) {
        int x, y;
        cin >> x >> y;
        nbr[x].push_back(y);
        nbr[y].push_back(x);
    }
    dfs(1, 0);
    cout << a[1] + f[1] << "\n";
    for(int i = 1; i <= n; ++i) {
        nbr[i].clear();
        dp[i] = f[i] = a[i] = 0;
    }
}

signed main() {
    // freopen("1.in", "r", stdin);
    ios :: sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int t;
    cin >> t;
    while(t--)
        solve();
    return 0;
}
