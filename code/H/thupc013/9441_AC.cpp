#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); i++)
#define DF(i, a, b) for (int i = (a); i >= (b); i--)
inline void chkmin(int& a, int b) { if (a > b) a = b; }
inline void chkmax(int& a, int b) { if (a < b) a = b; }

const int N = 2000010, M = N << 1, mod = 1e9 + 7;   

int h[N], e[M], ne[M], idx;
int A[N], B[N];
int n, a[N];

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx++;
}

void dfs(int u, int father)
{
    A[u] = B[u] = max(0LL, -a[u]);
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dfs(j, u);
        int d = a[j] - a[u];
        if (A[j] + max(0LL, d) >= A[u])
            B[u] = A[u], A[u] = A[j] + max(0LL, d);
        else chkmax(B[u], A[j] + max(0LL, d));
        if (B[j] + min(0LL, d) >= A[u])
            B[u] = A[u], A[u] = B[j] + min(0LL, d);
        else chkmax(B[u], B[j] + min(0LL, d));   
    }
}

void solve()
{
    cin >> n;
    F(i, 1, n) cin >> a[i], h[i] = -1;
    idx = 0;
    F(i, 1, n - 1)
    {
        int a, b;
        cin >> a >> b;
        add(a, b), add(b, a);
    }
    dfs(1, -1);
    cout << A[1] + B[1] + a[1] << "\n";
}

signed main()
{
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int te; cin >> te;
    while (te--) solve();
    return 0;
}