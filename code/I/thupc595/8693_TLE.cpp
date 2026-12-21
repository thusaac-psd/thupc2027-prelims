#include <iostream>
#include <map>
using namespace std;
using ll = long long;

//idealize持续保持备战ICPC Created in 2026-12-13 13:35:34
struct node {
    pair<ll, ll> a, b, c;

    bool operator==(const node &now) const {
        return now.a == a && now.b == b && now.c == c;
    }

    node() {
        a = b = c = {0, 0};
    }
};

bool dfs(node u, node &n, ll cnt, map<pair<ll, pair<ll, pair<ll, pair<ll, pair<ll, ll> > > > >, ll> &f) {
    if (cnt >= 1e3) return false;
    if (u == n) return true;
    pair<ll, pair<ll, pair<ll, pair<ll, pair<ll, ll> > > > > now = {
        u.a.first, {u.a.second, {u.b.first, {u.b.second, {u.c.first, u.c.second}}}}
    };
    if (f.find(now) != f.end()) {
        return false;
    }
    f[now] = 1;
    node a = u;
    a.a = {u.b.first + u.c.first - u.a.first, u.b.second + u.c.second - u.a.second};
    if (dfs(a, n, cnt + 1, f)) return true;
    a = u;
    a.b = {u.a.first + u.c.first - u.b.first, u.a.second + u.c.second - u.b.second};
    if (dfs(a, n, cnt + 1, f)) return true;
    a = u;
    a.c = {u.a.first + u.b.first - u.c.first, u.a.second + u.b.second - u.c.second};
    if (dfs(a, n, cnt + 1, f)) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll t;
    cin >> t;
    while (t--) {
        node u, n;
        cin >> u.a.first >> u.a.second >> u.b.first >> u.b.second >> u.c.first >> u.c.second;
        cin >> n.a.first >> n.a.second >> n.b.first >> n.b.second >> n.c.first >> n.c.second;
        map<pair<ll, pair<ll, pair<ll, pair<ll, pair<ll, ll> > > > >, ll> f;
        if (dfs(u, n, 0, f)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
}