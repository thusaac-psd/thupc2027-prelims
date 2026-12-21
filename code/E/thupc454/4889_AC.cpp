#include <bits/stdc++.h>
#define rep(i, x, y) for (int i = (x); i <= (y); ++i)
#define drep(i, x, y) for (int i = (x); i >= (y); --i)
#define pb push_back
#define pii pair<int, int>
#define fi first
#define se second
#define ALL(A) (A).begin(), (A).end()
#define fastio ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ep emplace_back
using namespace std;
using i64 = long long; using u64 = unsigned long long; using db = double; using lb = double;
template<typename T> inline void cmin(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> inline void cmax(T &x, const T &y) { x = x > y ? x : y; }
const int N = 2e5 + 5;
int n, m, c[N];
int main() {
    cin >> n;
    cout << (n + 1) / 2 << endl;
    vector<pii> ans;
    rep(i, 1, (n + 1) / 2) cout << i << ' ' << i + n / 2 - 1 << endl, ans.ep(i, i + n / 2 - 1);
    int L = 1, R = n, flg = 0;
    string s; cin >> s;
    rep(i, 0, ans.size() - 1) {
        if(s[i] == '1') ++c[ans[i].fi], --c[ans[i].se + 1];
        else ++c[1], --c[ans[i].fi], ++c[ans[i].se + 1];
    }
    rep(i, 1, n) c[i] += c[i - 1];
    rep(i, 1, n) if(c[i] == ans.size()) cout << i << endl, exit(0);
    return 0;
}