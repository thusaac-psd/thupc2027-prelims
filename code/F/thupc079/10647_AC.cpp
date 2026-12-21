#include <bits/stdc++.h>
#define int long long
#define pii pair <int, int>
using namespace std;
const int N = 1e6 + 5, M = 60;
int ts, A, B, pos[N], a[N], s1[M][M], s2[M][M];
vector <int> p[M][M];
vector <vector <int> > ans; 
bool dfs(int x, int y, int id) {
    if (x < 0 || y < 0) return 0;
    // cerr << x << ' ' << y << ' ' << id << '\n';
    if (p[x][y].size()) {
        int t = p[x][y].back(); p[x][y].pop_back();
        for (int i = y; i <= B; i++) s1[x][i]--;
        for (int i = x; i <= A; i++) s2[i][y]--;
        pos[id] = t; return 1; 
    }
    if (s2[x][y]) {
        vector <int> o = {id}; 
        if (!dfs(x - 1, y, id)) return 0;
        o.push_back(++ts); 
        if (!dfs(x - 1, y, ts)) return 0;
        ans.push_back(o); 
    } else {
        vector <int> o = {id};   
        if (!dfs(x, y - 1, ts)) return 0;
        o.push_back(++ts);
        if (!dfs(x, y - 1, ts)) return 0;
        o.push_back(++ts); 
        if (!dfs(x, y - 1, ts)) return 0;
        ans.push_back(o); 
    }
    return 1; 
} 
inline void solve() {
    int n, sum = 0; cin >> n; ts = n; 
    for (int i = 1; i <= n; i++) 
        cin >> a[i], sum += a[i];
    A = 0, B = 0;
    while (sum % 2 == 0) sum /= 2, A++;
    while (sum % 3 == 0) sum /= 3, B++;
    for (int i = 0; i <= A; i++)
        for (int j = 0; j <= B; j++) 
            s1[i][j] = s2[i][j] = 0, p[i][j].clear();
    for (int i = 1; i <= n; i++) {
        int x = 0, y = 0;
        while (a[i] % 2 == 0) a[i] /= 2, x++;
        while (a[i] % 3 == 0) a[i] /= 3, y++;
        if (x > A || y > B || a[i] ^ sum)
            return cout << "No\n", void();
        p[x][y].push_back(i), s1[x][y]++, s2[x][y]++;
    }
    for (int i = 0; i <= A; i++)
        for (int j = 0; j <= B; j++) {
            if (j) s1[i][j] += s1[i][j - 1];
            if (i) s2[i][j] += s2[i - 1][j];
        }
    ans.clear();
    if (!dfs(A, B, ++ts)) 
        return cout << "No\n", void(); 
    for (auto &p : ans) {
        int mn = n + 1; vector <int> t = p; 
        for (auto i : p) mn = min(mn, pos[i]);
        for (auto &i : p) i = pos[i]; 
        sort(p.begin(), p.end());
        for (auto i : t) pos[i] = mn;
    }
    cout << "Yes\n" << ans.size() << '\n';
    for (auto p : ans) {
        cout << p.size() << ' '; 
        for (auto i : p) cout << i << ' ';
        cout << '\n';
    } 
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}