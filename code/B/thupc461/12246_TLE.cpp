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

bool memst;

int n, tot, cnt, st;
int head[M], nxt[M], fa[M], fail[M];
char c[M];
bool ed[M];

int pos[N], dep[M];

int q[N], l, r;
unsigned char vis[M], tag[M];
bool ok[M];
int cur;
int rt[27][27][27];

int stk[N];
int val[N], linkn[N];
int buk[M];

int num[M], ch[N][26], totc;

bool memed;

char s[M]; 

inline int get(int x, int v) {
    if (num[x])
        return ch[num[x]][v - 1];
    int y = head[x];
    return c[y] == v ? y : 0;
}
inline int insrt(int &len) {
    int x = 0, i = 0;
    for (; s[i]; i++) {
        int y = get(x, s[i] - 'a' + 1);
        if (!y)
            break;
        x = y;
    }
    for (; s[i]; i++) {
        int y = ++tot;
        c[y] = s[i] - 'a' + 1;
        dep[y] = i + 1;
        fa[y] = x;
        if (head[x]) {
            if (!num[x]) {
                num[x] = ++totc;
                ch[totc][c[head[x]] - 1] = head[x];
            }
            ch[num[x]][c[y] - 1] = y;
        }
        if (head[x])
            nxt[y] = head[x];
        head[x] = y;
        x = y;
    }
    len = i;
    if (!ed[x])
        ed[x] = 1, cnt++;
    return x;
}
void init() {
    for (int x = head[0]; x; x = nxt[x]) {
        rt[0][0][(int)c[x]] = x;
    }
    for (int x = head[0]; x; x = nxt[x]) { 
        int a = c[x];
        for (int i = 1; i <= 26; i++)
            rt[0][a][i] = rt[0][0][i];
        for (int y = head[x]; y; y = nxt[y]) {
            int b = c[y];
            rt[0][a][b] = y;
            fail[y] = rt[0][0][b];
        }
    }

    for (int x = head[0]; x; x = nxt[x]) {
        for (int y = head[x]; y; y = nxt[y]) {
            int a = c[x], b = c[y], f = fail[y];
            for (int i = 1; i <= 26; i++)
                rt[a][b][i] = rt[0][(int)c[f]][i];
            for (int z = head[y]; z; z = nxt[z])
                rt[a][b][(int)c[z]] = z;
        }
    }
}
inline void build() {
    init();
    int top = 0;
    for (int i = 1; i <= tot; i++) {
        if (dep[i] <= 2 || vis[i])
            continue;
        buk[++top] = i;
        while (top) {
            int x = buk[top], p = fa[x];
            if (dep[p] > 2 && !vis[p]) {
                buk[++top] = p;
                continue;
            }
            int f = fail[x] ? fail[x] : fail[p];
            int v = c[x], y = 0;
            while (dep[f] > 2) {
                y = get(f, v);
                if (y || !vis[f])
                    break;
                f = fail[f];
            }
            if (dep[f] <= 2)
                y = rt[c[fa[f]]][c[f]][v];
            else if (!y) {
                fail[x] = f;
                buk[++top] = f;
                continue;
            }
            fail[x] = y;
            vis[x] = 3;
            top--;
        }
    }
    memset(buk, 0, (tot + 1) * sizeof (int));
}

inline void dfs(int x) {
    if (vis[x] == cur)
        return ;
    int top = 0;
    while (x) {
        vis[x] = cur;
        if (ed[x])
            q[++r] = x;
        int son = 0;
        for (int y = head[x]; y; y = nxt[y]) {
            if (vis[y] == cur)
                continue;
            if (!son)
                son = y;
            else 
                stk[++top] = y;
        }
        if (son)
            x = son;
        else if (top) 
            x = stk[top--];
        else
            break;
    }
}
inline void jump(int id, int x, int k, int *up) {
    while (x && tag[x] != cur) {
        tag[x] = cur;
        if (cur == 2 && !ok[x]) {
            x = up[x];
            continue;
        }
        if (dep[x] < k) {
            val[id] = x;
            linkn[id] = buk[dep[x]];
            buk[dep[x]] = id;
            return ;
        }
        dfs(x);
        x = up[x];
    }
}
int calc(int *up, int mx) {
    cur++;
    l = 1, r = 0;
    if (cur > 1)
        memset(buk, 0, (mx + 1) * sizeof (int));
    jump(1, st, mx, up);
    for (int k = mx; k >= 1; k--) {
        if (!buk[k] && l > r)
            continue;
        for (int i = buk[k], j; i; i = j) {
            j = linkn[i];
            int x = val[i];
            dfs(x);
            jump(i, up[x], k, up);
        }
        while (l <= r) {
            if (r == cnt)
                return k;
            int x = q[l++];
            if (x != st)
                jump(l, x, k, up);
        }
        if (r == cnt)
            return k;
    }
    return 0;
}

void slv() {
    scanf("%d", &n);
    int mn = inf;
    for (int i = 1, len; i <= n; i++) {
        scanf("%s", s);
        pos[i] = insrt(len);
        if (len < mn)
            mn = len, st = pos[i];
    }
    if (cnt == 1) {
        cout << mn << '\n';
        return ;
    }
    
    build();
    int ans = calc(fail, mn);
    if (!ans) {
        cout << "0\n";
        return ;
    }
    for (int i = 1; i <= n; i++) {
        int x = pos[i];
        if (ok[x])
            continue;
        head[x] = 0;
        while (x) {
            ok[x] = 1;
            int y = fail[x];
            if (!y)
                break;
            if (!ok[y])
                head[y] = 0;
            nxt[x] = head[y];
            head[y] = x;
            if (ok[y])
                break;
            x = y;
        }
    }
    ans = min(ans, calc(fa, ans));
    cout << ans << '\n';
}

int main() {
    ll T = 1;
    // cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    cerr << "memuse: " << (int)(&memed - &memst) / 1048576 << '\n';
    return 0;
}