#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define eb emplace_back

const ll N = 1.5e5 + 5;
const ll inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;

const int M = 1.5e7 + 5;

int n, mn = inf;
string s[N];

int tot;

int head[M], nxt[M];
char c[M];

int fail[M], ed[M];
int pos[N];
int dep[M];

int get(int x, char ch) {
    for (int i = head[x]; i; i = nxt[i])
        if (c[i] == ch)
            return i;
    return 0;
}
int insrt(string &s) {
    int x = 0;
    for (auto ch: s) {
        int y = get(x, ch);
        if (!y) {
            y = ++tot;
            head[y] = fail[y] = ed[y] = 0;
            dep[y] = dep[x] + 1;
            c[y] = ch;
            nxt[y] = head[x];
            head[x] = y;
        }
        x = y;
    }
    ed[x] = 1;
    return x;
}

queue<int> q;
void build() {
    for (int x = head[0]; x; x = nxt[x])
        q.push(x);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y = head[x]; y; y = nxt[y]) {
            int f = fail[x];
            while (f && !get(f, c[y]))
                f = fail[f];
            fail[y] = get(f, c[y]);
            q.push(y);
        }
    }
}

bool vis[M] = {};
void dfs(int x) {
    if (vis[x])
        return ;
    vis[x] = 1;
    if (ed[x])
        q.push(x);
    for (int y = head[x]; y; y = nxt[y])
        dfs(y);
}
bool chk(int k) {
    for (int i = 0; i <= tot; i++)
        vis[i] = 0;
    q.push(pos[1]);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        // cerr << "front = " << x << ":";
        while (dep[x] >= k) { // 枚举 len >= k 的后缀
            // cerr << "dfs(" << x << ")";
            dfs(x);
            // cerr << "- dfs done -";
            x = fail[x];
        }
        // cerr << '\n';
    }
    for (int i = 1; i <= n; i++)
        if (!vis[pos[i]])
            return 0;
    return 1;
}
int calc() {
    tot = head[0] = 0;
    for (int i = 1; i <= n; i++)
        pos[i] = insrt(s[i]);
    build();
    // cerr << "OK!\n";
    // return 0;
    int l = 0, r = mn;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        // cerr << "WOW ! check: " << mid << '\n'; 
        if (chk(mid))
            l = mid;
        else
            r = mid - 1;
        // cerr << "check done\n";
    }
    return l;
}
void slv() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        mn = min(mn, (int)s[i].size());
    }
    int ans = calc();
    // return ;
    for (int i = 1; i <= n; i++)
        reverse(s[i].begin(), s[i].end());
    ans = min(ans, calc());
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    ll T = 1;
    // cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    return 0;
}