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
    ll mxad = 0, mxad2 = 0, mxms = 0, mxms2 = 0;
    
    for (int i = head[g]; i; i = nxt[i])
        if (to[i] ^ fa) {
            dfs(to[i], g);
            f[g] += f[to[i]] - ad[to[i]] - ms[to[i]];
            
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
    
    f[g] += mxad + mxms;
    
    if (mxad == mxad2) {
        a[g] += mxad;
        ad[g] = mxad;
    } else {
        a[g] += mxad2;
        ad[g] = mxad2;
    }
    
    if (mxms == mxms2) {
        a[g] -= mxms;
        ms[g] = mxms;
    } else {
        a[g] -= mxms2;
        ms[g] = mxms2;
    }
    
    mxad -= mxad2, mxms -= mxms2;
    
    if (a[g] > 0 && mxms <= a[g]) {
        f[g] += a[g] - mxms;
        ms[g] += a[g];
        mxms = 0;
    } else if (a[g] > 0)
        mxms -= a[g], ms[g] += a[g];
    
    if (a[g] < 0 && mxad <= abs(a[g])) {
        f[g] += abs(a[g]) - mxad;
        ad[g] += abs(a[g]);
        mxad = 0;
    } else if (a[g] < 0)
        mxad -= abs(a[g]), ad[g] += abs(a[g]);
    
    ad[g] += min(mxad, mxms), ms[g] += min(mxad, mxms);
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