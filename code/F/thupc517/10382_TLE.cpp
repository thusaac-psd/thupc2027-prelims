#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
ll S;
map<ll, ll> keys;  
map<ll, vector<int>> app;
vector<pair<int, vector<int>>> ops; 

bool dfs() {
    while (!keys.empty() && keys.begin()->second == 0) keys.erase(keys.begin());
    if (keys.empty()) return false;
    if (keys.size() == 1) { 
        auto it = keys.begin();
        if (it->second == 1) return it->first == S;
    }
    auto it = keys.begin();
    ll v = it->first, c = it->second;
    keys.erase(it); 
    vector<int> ids = app[v];   
    app[v].clear();

    for (ll q = 0; q <= c / 3; q++) {
        if ((c - 3 * q) % 2) continue;
        ll p = (c - 3 * q) / 2;
        size_t opBase = ops.size(); 
        size_t s2 = app[2 * v].size(), s3 = app[3 * v].size();
        size_t pos = 0;
        for (ll i = 0; i < p; i++) {  
            int a = ids[pos], b = ids[pos + 1]; pos += 2;
            ops.push_back({2, {a, b}});
            app[2 * v].push_back(min(a, b)); 
        }
        for (ll i = 0; i < q; i++) {
            int a = ids[pos], b = ids[pos + 1], d = ids[pos + 2]; pos += 3;
            ops.push_back({3, {a, b, d}});
            app[3 * v].push_back(min(min(a, b), d));
        }
        if (p) keys[2 * v] += p;
        if (q) keys[3 * v] += q;
        if (dfs()) return true;
        if (p) { keys[2 * v] -= p; if (keys[2 * v] == 0) keys.erase(2 * v); }
        if (q) { keys[3 * v] -= q; if (keys[3 * v] == 0) keys.erase(3 * v); }
        app[2 * v].resize(s2);
        app[3 * v].resize(s3);
        ops.resize(opBase);
    }
    keys[v] = c;
    app[v] = ids;
    return false;
}

void solve() {
    cin >> n;
    keys.clear(); app.clear(); ops.clear();
    S = 0;
    for (int i = 1; i <= n; i++) {
        ll a; cin >> a;
        keys[a]++; S += a;
        app[a].push_back(i);
    }
//	for (auto it=route.begin();it!=route.end();it++) cout << it->first << '\n';
    if (!dfs()) { cout << "No\n"; return; }
    cout << "Yes\n" << ops.size() << '\n';
    for (auto &op : ops) {
        cout << op.first;
        for (int x : op.second) cout << ' ' << x;
        cout << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) solve(); // solve
    return 0;
}