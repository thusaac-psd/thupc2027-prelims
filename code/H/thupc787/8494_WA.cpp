#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int T, n, u, v, cnt, tot, head[2000005], to[4000005], nxt[4000005], fa[2000005], p[2000005];
ll a[2000005], f[2000005], ad[2000005], ms[2000005];
queue<int> q;

void add(int u, int v) {
    nxt[++cnt] = head[u];
    head[u] = cnt;
    to[cnt] = v;
}

int main() {
    scanf("%d", &T);
    
    while (T--) {
        scanf("%d", &n);
        memset(head, cnt = tot = 0, sizeof(int) * (n + 5));
        memset(f, 0, sizeof(ll) * (n + 5));
        memset(ad, 0, sizeof(ll) * (n + 5));
        memset(ms, 0, sizeof(ll) * (n + 5));
        
        for (int i = 1; i <= n; ++i)
            scanf("%lld", &a[i]);
        
        for (int i = 1; i < n; ++i) {
            scanf("%d %d", &u, &v);
            add(u, v), add(v, u);
        }
        
        q.push(1);
        
        while (!q.empty()) {
            p[++tot] = u = q.front();
            q.pop();
            
            for (int i = head[u]; i; i = nxt[i])
                if (to[i] ^ fa[u]) {
                    fa[to[i]] = u;
                    q.push(to[i]);
                }
        }
        
        for (int k = n; k; --k) {
            ll mxad = 0, mxad2 = 0, mxms = 0, mxms2 = 0;
            
            for (int i = head[u = p[k]]; i; i = nxt[i])
                if (to[i] ^ fa[u]) {
                    f[u] += f[to[i]] - ad[to[i]] - ms[to[i]];
                    
                    if (ad[to[i]] > mxad) {
                        mxad2 = mxad;
                        mxad = ad[to[i]];
                    } else
                        mxad2 = max(mxad2, ad[to[i]]);
                    
                    if (ms[to[i]] > mxms) {
                        mxms2 = mxms;
                        mxms = ms[to[i]];
                    } else
                        mxms2 = max(mxms2, ms[to[i]]);
                }
            
            f[u] += mxad + mxms;
            
            if (mxad == mxad2) {
                a[u] += mxad;
                ad[u] = mxad;
            } else {
                a[u] += mxad2;
                ad[u] = mxad2;
            }
            
            if (mxms == mxms2) {
                a[u] -= mxms;
                ms[u] = mxms;
            } else {
                a[u] -= mxms2;
                ms[u] = mxms2;
            }
            
            mxad -= mxad2, mxms -= mxms2;
            
            if (a[u] > 0 && mxms <= a[u]) {
                f[u] += a[u] - mxms;
                ms[u] += a[u];
                mxms = 0;
            } else if (a[u] > 0)
                mxms -= a[u], ms[u] += a[u];
            
            if (a[u] < 0 && mxad <= abs(a[u])) {
                f[u] += abs(a[u]) - mxad;
                ad[u] += abs(a[u]);
                mxad = 0;
            } else if (a[u] < 0)
                mxad -= abs(a[u]), ad[u] += abs(a[u]);
            
            ad[u] += min(mxad, mxms), ms[u] += min(mxad, mxms);
        }
        
        printf("%lld\n", f[1]);
    }
    
    return 0;
}