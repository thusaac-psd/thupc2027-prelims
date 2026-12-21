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

int bfn[M];
int q[N], l, r;
int vis[M], tag[M], ok[M];
int cur;
int rt[27][27][27];

int stk[N];
int val[N], linkn[N];
vector<int> buk;

int num[M], ch[N][26], totc;

bool memed;

char s[M]; 

inline int get(int x, int v) {
    if (num[x])
        return ch[num[x]][v - 1];
    for (int i = head[x]; i; i = nxt[i])
        if (c[i] == v)
            return i;
    return 0;
}
inline int insrt(int &len) {
    int x = 0, i = 0;
	len = strlen(s);
    for (; i < len; i++) {
        int y = get(x, s[i] - 'a' + 1);
        if (!y)
            break;
        x = y;
    }
    for (; i < len; i++) {
        int y = ++tot;
        c[y] = s[i] - 'a' + 1;
        dep[y] = dep[x] + 1;
        fa[y] = x;
        nxt[y] = head[x];
        head[x] = y;
        x = y;
    }
    if (!ed[x])
        ed[x] = 1, cnt++;
    return x;
}
void init() {
    for (int x = 0; x <= tot; x++) {
        if (!head[x] || !nxt[head[x]])
            continue;
        num[x] = ++totc;
        for (int y = head[x]; y; y = nxt[y])
            ch[totc][c[y] - 1] = y;
    }
    for (int x = head[0]; x; x = nxt[x]) {
        rt[0][0][(int)c[x]] = x;
        ok[x] = 1;
    }
    for (int x = head[0]; x; x = nxt[x]) { 
        int a = c[x];
        for (int i = 1; i <= 26; i++)
            rt[0][a][i] = rt[0][0][i];
        for (int y = head[x]; y; y = nxt[y]) {
            int b = c[y];
            rt[0][a][b] = y;
            fail[y] = rt[0][0][b];
            ok[y] = 1;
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
    ok[0] = 1;
}
inline void build() {
    init();
    vector<int> q;
    for (int i = 1; i <= tot; i++) {
        if (ok[i])
            continue;
        q.pb(i);
        while (!q.empty()) {
            int x = q.back();
            if (!ok[fa[x]]) {
                int f = fail[fa[i]];
                if (dep[f] <= 2) {
                    fail[i] = rt[(int)c[fa[f]]][(int)c[f]][(int)c[i]];
                    ok[i] = 1;
                    continue;
                }
                int y = get(f, c[i]);
                if (y) {
                    fail[i] = y;
                    ok[i] = 1;
                    continue;
                }
                
                q.pb(fa[x]);
                continue;
            }
            int f = fail[x] ? fail[x] : fail[fa[x]];
            int ch = c[x], y = 0;
            while (dep[f] > 2) {
                y = get(f, ch);
                if (y || !ok[f])
                    break;
                f = fail[f];
            }
            if (dep[f] <= 2)
                y = rt[(int)c[fa[f]]][(int)c[f]][ch];
            else if (!y) {
                fail[x] = f;
                q.pb(f);
                continue;
            }

            fail[x] = y;
            ok[x] = 1;
            q.pop_back();
        }
    }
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
    buk.assign(mx + 1, 0);
    jump(1, st, mx, up);
    for (int k = mx; k >= 1; k--) {
        for (int i = buk[k], j; i; i = j) {
            j = linkn[i];
            int x = val[i];
            dfs(x);
            jump(i, up[x], k, up);
        }
        while (l <= r) {
            int x = q[l++];
            if (x != st)
                jump(l, x, k, up);
        }
        if (r == cnt)
            return k;
    }
    return 0;
}

int read() {
	int sum = 0; char c = getchar();
	while(!isdigit(c))
		c = getchar();
	while(isdigit(c))
		sum = sum * 10 + c - '0', c = getchar();
	return sum;
}
void write(int x) {
	if(x <= 9) {
		putchar(x + '0');
		return ;
	}
	write(x / 10);
	putchar(x % 10 + '0');
}
void slv() {
	n = read();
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
    memset(head, 0, (tot + 1) * sizeof(int));
    for (int i = 1; i <= n; i++) {
        int x = pos[i];
        while (x && ok[x]) {
            ok[x] = 0;
            head[x] = 0;
            x = fail[x];
        }
    }
    for (int i = 1; i <= tot; i++) {
        int x = fa[i];
        if (x && ok[x])
            fa[i] = fa[x];
        if (ok[i] || !fail[i])
            continue;
        x = fail[i];
        nxt[i] = head[x];
        head[x] = i;
    }
    ans = min(ans, calc(fa, ans));
    write(ans), putchar('\n');
}

int main() {
	int T = 1;
    // cin >> T;
    while (T--)
        slv();
    cerr << "time use:" << 1. * clock() / CLOCKS_PER_SEC << '\n';
    cerr << "memuse: " << (int)(&memed - &memst) / 1048576 << '\n';
    return 0;
}