#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

struct Edge {
    int v, next;

    Edge(int x = 0, int y = 0) {
        v = x;
        next = y;
    }
} E[4000001];
int head[2000001], cnt;

void addEdge(int u, int v) {
    E[++cnt] = Edge(v, head[u]);
    head[u] = cnt;
}

int t, n;
int a[2000001];
long long dp[2000001];
long long dpcs[2000001];
int pos[2000001];
int possum[2000001];
int mxpos[2000001][3];
int neg[2000001];
int negsum[2000001];
int mxneg[2000001][3];

void calcDp(int u) {
    pos[u] = mxpos[u][1];
    neg[u] = mxneg[u][1];
    int v = a[u] + pos[u] - neg[u];
    if(v > 0) neg[u] += v;
    if(v < 0) pos[u] += -v;
    long long s = dpcs[u] + pos[u] + neg[u] - (possum[u] - mxpos[u][0] + min(mxpos[u][0], pos[u])) - (negsum[u] - mxneg[u][0] + min(mxneg[u][0], neg[u]));
    dp[u] = s;
}

void initDfs(int u, int fa) {
    dpcs[u] = 0;
    pos[u] = neg[u] = possum[u] = negsum[u] = 0;
    for(int j = 0;j < 3;j++) mxpos[u][j] = mxneg[u][j] = 0;
    for(int i = head[u];i;i = E[i].next) {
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

int main() {
    scanf("%d", &t);
    while(t--) {
        scanf("%d", &n);
        for(int i = 1;i <= n;i++) head[i] = 0;
        for(int i = 1;i <= n;i++) {
            scanf("%d", &a[i]);
        }
        for(int i = 1, u, v;i < n;i++) {
            scanf("%d%d", &u, &v);
            addEdge(u, v);
            addEdge(v, u);
        }
        initDfs(1, 0);
        printf("%lld\n", dp[1]);
    }
    return 0;
}
