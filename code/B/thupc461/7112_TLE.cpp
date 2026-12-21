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

int n, tot, cnt, st;
int head[M], nxt[M], fa[M], fail[M];
char c[M];
bool ed[M];

int bfn[M];
int q[N], l, r;
int vis[M], tag[M], ok[M];
int cur;

int get(int x, char ch) {
    for (int i = head[x]; i; i = nxt[i])
        if (c[i] == ch)
            return i;
    return 0;
}
int insrt(string &s) {
    int x = 0, i = 0, len = s.size();
    for (; i < len; i++) {
        int y = get(x, s[i]);
        if (!y)
            break;
        x = y;
    }
    for (; i < len; i++) {
        int y = ++tot;
        c[y] = s[i];
        fa[y] = x;
        nxt[y] = head[x];
        head[x] = y;
        x = y;
    }
    if (!ed[x])
        ed[x] = 1, cnt++;
    return x;
}
int build() {
    int l = 1, r = 0, dep = 0;
    for (int x = head[0]; x; x = nxt[x])
        bfn[++r] = x;
    while (l <= r) {
        int lim = r;
        dep++;
        while (l <= lim) {
            int x = bfn[l++];
            
            for (int y = head[x]; y; y = nxt[y]) {
                int f = fail[x], z = get(f, c[y]);
                while (f && !z)
                    f = fail[f], z = get(f, c[y]);
                fail[y] = z;
                bfn[++r] = y;
            }
        }
        bfn[lim] = -bfn[lim];
    }
    return dep;
}

void dfs(int x) {
    if (vis[x] == cur)
        return ;
    vis[x] = cur;
    if (ed[x])
        q[++r] = x;
    for (int y = head[x]; y; y = nxt[y])
        dfs(y);
}

int calc(int *up, int dep) {
    cur++;
    l = 1, r = 0;
    for (int x = st; x; x = up[x])
        tag[x] = cur;
    for (int i = tot; i >= 1; i--) {
        int x = abs(bfn[i]);
        ok[x] = cur;
        if (tag[x] == cur)
            dfs(x);
        if (i > 1 && bfn[i - 1] > 0)
            continue;
        while (l <= r) {
            int u = q[l++];
            while (u && tag[u] != cur) {
                tag[u] = cur;
                if (ok[u] == cur)
                    dfs(u);
                u = up[u];
            }
        }
        if (r == cnt)
            return dep;
        dep--;
    }
    return 0;
}
void slv() {
    cin >> n;
    string s;
    for (int i = 1; i <= n; i++) {
        cin >> s;
        int x = insrt(s);
        if (i == 1)
            st = x;
    }
    if (cnt == 1) {
        cout << s.size() << '\n';
        return ;
    }
    int dep = build();
    int ans = calc(fail, dep);
    if (!ans) {
        cout << "0\n";
        return ;
    }
    memset(head, 0, (tot + 1) * sizeof(int));
    for (int i = 1; i <= tot; i++) {
        int x = fail[i];
        nxt[i] = head[x];
        head[x] = i;
    }
    ans = min(ans, calc(fa, dep));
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