#include <iostream>
#include <cassert>
#include <cstdio>

using namespace std;

struct Edge {
    long long v, next;

    Edge(long long x = 0, long long y = 0) {
        v = x;
        next = y;
    }
} E[4000001];
long long head[2000001], cnt;

void addEdge(long long u, long long v) {
    E[++cnt] = Edge(v, head[u]);
    head[u] = cnt;
}

long long t, n;
long long a[2000001];
long long dp[2000001];
long long dpcs[2000001];
long long pos[2000001];
long long possum[2000001];
long long mxpos[2000001][3];
long long neg[2000001];
long long negsum[2000001];
long long mxneg[2000001][3];

void calcDp(long long u) {
    pos[u] = mxpos[u][1];
    neg[u] = mxneg[u][1];
    long long v = a[u] + pos[u] - neg[u];
    if(v > 0) neg[u] += v;
    if(v < 0) pos[u] += -v;
    // long long s = 
    //     dpcs[u] + pos[u] + neg[u] 
    //     - (possum[u] - mxpos[u][0] + min(mxpos[u][0], pos[u])) 
    //     - (negsum[u] - mxneg[u][0] + min(mxneg[u][0], neg[u]));
    // dp[u] = s;
    dp[u] = dpcs[u] - possum[u] - negsum[u]
        + mxpos[u][1] + mxneg[u][1]
        + mxpos[u][0] - mxpos[u][1]
        + mxneg[u][0] - mxneg[u][1]
        + max(0LL, max(-v - (mxpos[u][0] - mxpos[u][1]), v - (mxneg[u][0] - mxneg[u][1])));
}

void initDfs(long long u, long long fa) {
    dpcs[u] = 0;
    pos[u] = neg[u] = possum[u] = negsum[u] = 0;
    for(long long j = 0;j < 3;j++) mxpos[u][j] = mxneg[u][j] = 0;
    for(long long i = head[u];i;i = E[i].next) {
        if(E[i].v == fa) continue;
        initDfs(E[i].v, u);
        dpcs[u] += dp[E[i].v];
        // update u mxpos,mxneg,possum,negsum
        if(pos[E[i].v] > mxpos[u][0]) {
            mxpos[u][2] = mxpos[u][1];
            mxpos[u][1] = mxpos[u][0];
            mxpos[u][0] = pos[E[i].v];
        } else if(pos[E[i].v] > mxpos[u][1]) {
            mxpos[u][2] = mxpos[u][1];
            mxpos[u][1] = pos[E[i].v];
        } else if(pos[E[i].v] > mxpos[u][2]) {
            mxpos[u][2] = pos[E[i].v];
        }
        if(neg[E[i].v] > mxneg[u][0]) {
            mxneg[u][2] = mxneg[u][1];
            mxneg[u][1] = mxneg[u][0];
            mxneg[u][0] = neg[E[i].v];
        } else if(neg[E[i].v] > mxneg[u][1]) {
            mxneg[u][2] = mxneg[u][1];
            mxneg[u][1] = neg[E[i].v];
        } else if(neg[E[i].v] > mxneg[u][2]) {
            mxneg[u][2] = neg[E[i].v];
        }
        possum[u] += pos[E[i].v];
        negsum[u] += neg[E[i].v];
    }
    // calc u pos,neg,dp
    calcDp(u);
    // printf("%d:%d\n", u, dp[u]);
}

long long calcDfs(int u, int fa) {
    long long res = dp[u];
    for(long long i = head[u];i;i = E[i].next) {
        if(E[i].v == fa) continue;
        long long tmpdp = dp[u], tmpvdp = dp[E[i].v];
        long long tmpdpcs = dpcs[u], tmpvdpcs = dpcs[E[i].v];
        long long tmppos = pos[u], tmpneg = neg[u];
        long long tmpvpos = pos[E[i].v], tmpvneg = neg[E[i].v];
        long long tmpspos = possum[u], tmpsneg = negsum[u];
        long long tmpvspos = possum[E[i].v], tmpvsneg = negsum[E[i].v];
        long long tmpmxpos[3] = {mxpos[u][0], mxpos[u][1], mxpos[u][2]};
        long long tmpmxneg[3] = {mxneg[u][0], mxneg[u][1], mxneg[u][2]};
        long long tmpvmxpos[3] = {mxpos[E[i].v][0], mxpos[E[i].v][1], mxpos[E[i].v][2]};
        long long tmpvmxneg[3] = {mxneg[E[i].v][0], mxneg[E[i].v][1], mxneg[E[i].v][2]};
        // update u mxpos,mxneg,possum,negsum
        if(mxpos[u][0] == pos[E[i].v]) {
            mxpos[u][0] = mxpos[u][1];
            mxpos[u][1] = mxpos[u][2];
        } else if(mxpos[u][1] == pos[E[i].v]) {
            mxpos[u][1] = mxpos[u][2];
        }
        if(mxneg[u][0] == neg[E[i].v]) {
            mxneg[u][0] = mxneg[u][1];
            mxneg[u][1] = mxneg[u][2];
        } else if(mxneg[u][1] == neg[E[i].v]) {
            mxneg[u][1] = mxneg[u][2];
        }
        possum[u] -= pos[E[i].v];
        negsum[u] -= neg[E[i].v];
        dpcs[u] -= dp[E[i].v];
        // calc u pos,neg,dp
        calcDp(u);
        // update E[i].v mxpos,mxneg,possum,negsum
        if(pos[u] > mxpos[E[i].v][0]) {
            mxpos[E[i].v][2] = mxpos[E[i].v][1];
            mxpos[E[i].v][1] = mxpos[E[i].v][0];
            mxpos[E[i].v][0] = pos[u];
        } else if(pos[u] > mxpos[E[i].v][1]) {
            mxpos[E[i].v][2] = mxpos[E[i].v][1];
            mxpos[E[i].v][1] = pos[u];
        } else if(pos[u] > mxpos[E[i].v][2]) {
            mxpos[E[i].v][2] = pos[u];
        }
        if(neg[u] > mxneg[E[i].v][0]) {
            mxneg[E[i].v][2] = mxneg[E[i].v][1];
            mxneg[E[i].v][1] = mxneg[E[i].v][0];
            mxneg[E[i].v][0] = neg[u];
        } else if(neg[u] > mxneg[E[i].v][1]) {
            mxneg[E[i].v][2] = mxneg[E[i].v][1];
            mxneg[E[i].v][1] = neg[u];
        } else if(neg[u] > mxneg[E[i].v][2]) {
            mxneg[E[i].v][2] = neg[u];
        }
        possum[E[i].v] += pos[u];
        negsum[E[i].v] += neg[u];
        dpcs[E[i].v] += dp[u];
        // calc E[i].v pos,neg,dp
        calcDp(E[i].v);
        res = min(res, calcDfs(E[i].v, u));
        for(long long j = 0;j < 3;j++) {
            mxpos[u][j] = tmpmxpos[j];
            mxneg[u][j] = tmpmxneg[j];
            mxpos[E[i].v][j] = tmpvmxpos[j];
            mxneg[E[i].v][j] = tmpvmxneg[j];
        }
        pos[u] = tmppos;
        neg[u] = tmpneg;
        pos[E[i].v] = tmpvpos;
        neg[E[i].v] = tmpvneg;
        possum[u] = tmpspos;
        negsum[u] = tmpsneg;
        possum[E[i].v] = tmpvspos;
        negsum[E[i].v] = tmpvsneg;
        dpcs[u] = tmpdpcs;
        dpcs[E[i].v] = tmpvdpcs;
        dp[u] = tmpdp;
        dp[E[i].v] = tmpvdp;
    }
    return res;
}

int main() {
    scanf("%lld", &t);
    while(t--) {
        cnt = 0;
        scanf("%lld", &n);
        for(long long i = 1;i <= n;i++) head[i] = 0;
        for(long long i = 1;i <= n;i++) {
            scanf("%lld", &a[i]);
        }
        for(long long i = 1, u, v;i < n;i++) {
            scanf("%lld%lld", &u, &v);
            addEdge(u, v);
            addEdge(v, u);
        }
        initDfs(1, 0);
        long long tmpans = dp[1];
        long long tmp2ans = calcDfs(1, 1);
        printf("%lld\n", tmp2ans);
        // assert(tmpans == tmp2ans);
    }
    return 0;
}
