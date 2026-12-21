#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int T, n, u, v, cnt, head[2000005], to[4000005], nxt[4000005];
ll a[2000005], f[2000005], ad[2000005], ms[2000005];

void add(int u, int v) {
    nxt[++cnt] = head[u];
    head[u] = cnt;
    to[cnt] = v;
}

void dfs(int g, int fa) {
    ll mx = 0, mx2 = 0;
    
    for (int i = head[g]; i; i = nxt[i])
        if (to[i] ^ fa) {
            dfs(to[i], g);
            
            if (ad[to[i]] + min(0ll, a[to[i]] - a[g]) > mx) {
                mx2 = mx;
                mx = ad[to[i]] + min(0ll, a[to[i]] - a[g]);
            } else
                mx2 = max(mx2, ad[to[i]] + min(0ll, a[to[i]] - a[g]));
            
            if (ms[to[i]] + max(0ll, a[to[i]] - a[g]) > mx) {
                mx2 = mx;
                mx = ms[to[i]] + max(0ll, a[to[i]] - a[g]);
            } else
                mx2 = max(mx2, ms[to[i]] + max(0ll, a[to[i]] - a[g]));
        }
    
    ad[g] = max(mx2, max(0ll, -a[g]));
    ms[g] = max(mx, max(0ll, -a[g]));
    f[g] = a[g] + ad[g] + ms[g];
}

int main() {
    scanf("%d", &T);
    
    while (T--) {
        scanf("%d", &n);
        memset(head, cnt = 0, sizeof(int) * (n + 5));
        memset(f, 0, sizeof(ll) * (n + 5));
        memset(ad, 0, sizeof(ll) * (n + 5));
        memset(ms, 0, sizeof(ll) * (n + 5));
        
        for (int i = 1; i <= n; ++i)
            scanf("%lld", &a[i]);
        
        for (int i = 1; i < n; ++i) {
            scanf("%d %d", &u, &v);
            add(u, v), add(v, u);
        }
        
        dfs(1, 0);
        printf("%lld\n", f[1]);
    }
    
    return 0;
}