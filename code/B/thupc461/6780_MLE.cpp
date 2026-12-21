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

int e[M][26] = {{}};

int fail[M], ed[M];
int pos[N];
int dep[M];

int cnt;
bool tag[M];

int bfn[M];
bool vis[M] = {};
int q[M], l, r;

int get(int x, char ch) {
    return e[x][ch - 'a'];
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
            e[x][ch - 'a'] = y;

            c[y] = ch;
            nxt[y] = head[x];
            head[x] = y;
            vis[y] = 0;
            tag[y] = 0;
            for (int j = 0; j < 26; j++)
                e[y][j] = 0;
        }
        x = y;
    }
    if (!ed[x])
        ed[x] = 1, cnt++;
    return x;
}
void build() {
    int l = 1, r = 0;
    for (int x = head[0]; x; x = nxt[x])
        bfn[++r] = x;
    while (l <= r) {
        int x = bfn[l++];
        for (int y = head[x]; y; y = nxt[y]) {
            int f = fail[x];
            while (f && !get(f, c[y]))
                f = fail[f];
            fail[y] = get(f, c[y]);
            bfn[++r] = y;
        }
    }
}

void dfs(int x) {
    if (vis[x])
        return ;
    vis[x] = 1;
    if (ed[x])
        q[++r] = x;
    for (int y = head[x]; y; y = nxt[y])
        dfs(y);
}

void bfs(int k) {
    while (l <= r) {
        int x = q[l++];
        while (x) {
            if (dep[x] >= k)
                dfs(x);
            else
                tag[x] = 1;
            x = fail[x];
        }
    }
}

int calc() {
    tot = cnt = head[0] = 0;
    for (int i = 1; i <= n; i++)
        pos[i] = insrt(s[i]);
    build();

    // cerr << "tot = " << tot << '\n';
    // for (int i = 1; i <= tot; i++)
    //     cerr << bfn[i] << ' ';
    // cerr << '\n';
    // cerr << "OK!\n";
    // return 0;
    l = 1, r = 0;
    for (int x = pos[1]; x; x = fail[x])
        tag[x] = 1;

    int i = tot;
    while (i) {
        int k = dep[bfn[i]];
        while (i && dep[bfn[i]] == k) {
            int x = bfn[i--];
            if (tag[x])
                dfs(x);
        }
        bfs(k);
        if (r == cnt)
            return k;
    }
    return 0;
}
void slv() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        mn = min(mn, (int)s[i].size());
    }
    int ans = calc();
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