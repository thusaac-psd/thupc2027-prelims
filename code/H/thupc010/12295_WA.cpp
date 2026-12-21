#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<ll> A(n + 10), deg(n + 10), vis(n + 10);
    vector<vector<int>> eg(n + 10);

    for (int i = 1; i <= n; ++ i) cin >> A[i];
    for (int i = 1, x, y; i < n; ++ i) cin >> x >> y, eg[x].push_back(y), eg[y].push_back(x), ++ deg[x], ++ deg[y];

    if(n == 1) return cout << abs(A[1]) << "\n", []{}();
    vector<ll> maxs0(n + 10), se0(n + 10), maxs1(n + 10), se1(n + 10), now0(n + 10), now1(n + 10);

    ll ans = 0;

    queue<int> q;
    for (int i = 1; i <= n; ++ i) if(deg[i] == 1) q.push(i);

    int lst = 0;
    while(!q.empty()) {
        int o = q.front();
        lst = o;
        vis[o] = 1;
        q.pop();
        now0[o] = se0[o];
        now1[o] = se1[o];

        A[o] += now0[o] - now1[o];

        if(A[o] > 0) {
            now1[o] += A[o];
            ll del0 = maxs0[o] - se0[o], del1 = maxs1[o] - se1[o];
            ll mins = min(del0, del1);
            now0[o] += mins;
            now1[o] += mins;
            if(del0 > mins) ans += del0 - mins;
            else ans += max(0ll, del1 - mins - A[o]);
        } else {
            A[o] = -A[o];

            now0[o] += A[o];
            ll del0 = maxs0[o] - se0[o], del1 = maxs1[o] - se1[o];
            ll mins = min(del0, del1);
            now0[o] += mins;
            now1[o] += mins;
            if(del0 > mins) ans += max(0ll, del0 - mins - A[o]);
            else ans += del1 - mins;
        }


        for (int to : eg[o]) {
            if(vis[to]) continue;
            if(now0[o] > maxs0[to]) se0[to] = maxs0[to], maxs0[to] = now0[o];
            else if(now0[o] > se0[to]) se0[to] = now0[o];

            if(now1[o] > maxs1[to]) se1[to] = maxs1[to], maxs1[to] = now1[o];
            else if(now1[o] > se1[to]) se1[to] = now1[o];

            -- deg[to];
            if(deg[to] == 1) q.push(to);
        }
    }

    cout << ans + now0[lst] + now1[lst] << "\n";
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T;
    cin >> T;
    while(T --) solve();
}