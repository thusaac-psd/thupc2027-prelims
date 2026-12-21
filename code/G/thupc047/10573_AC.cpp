#include <bits/stdc++.h>

using namespace std;

#define int long long

int T; 

const int N = 2e6 + 20;
const int INF = 1e18;

int n, m;

int U[N], V[N], w[N], ord[N]; 
vector<int> G[N], rG[N];
int qs[N], iq[N], r[N], t[N], fa[N];


int find(int x) {
    return x == fa[x] ? x : fa[x] = find(fa[x]); 
}
void slv() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> U[i] >> V[i] >> w[i];
        G[U[i]].push_back(V[i]);
        rG[V[i]].push_back(U[i]);
    }
    int s, l; cin >> s >> l;
    for (int i = 1; i <= l; ++i) {
        cin >> qs[i];
        iq[qs[i]] = 1;
    } 
    vector<int> st; 
    st.push_back(s); r[s] = 1; 
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (auto v : G[u]) {
            if (!r[v]) r[v] = 1, st.push_back(v);
        }
    }
    for (int i = 1; i <= l; ++i) {
        if (!t[qs[i]]) t[qs[i]] = 1, st.push_back(qs[i]);
    }
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (auto v : rG[u]) {
            if (!t[v]) t[v] = 1, st.push_back(v); 
        }
    }
    for (int i = 1; i <= m; ++i) {
        ord[i] = i; 
    }
    sort(ord + 1, ord + 1 + m, [](int x, int y) {
        return w[x] > w[y]; 
    });
    for (int i = 0; i <= n; ++i) fa[i] = i; 
    int ans = 0; 
    for (int j = 1; j <= m; ++j) {
        int i = ord[j];
        int u = ::U[i], v = ::V[i];
        if (!r[u] || !t[v]) continue;
        int a = iq[u] ? 0 : u, b = iq[v] ? 0 : v; 
        if ((a = find(a)) == (b = find(b))) ans += w[i];
        else fa[a] = b; 
    }
    cout << ans << '\n';
}




signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    slv(); 

    return 0; 
}
/*
in:
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
out:
3
5
2
5
5
4000000000
0
*/
