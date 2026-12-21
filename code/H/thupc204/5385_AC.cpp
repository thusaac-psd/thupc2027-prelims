#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int P = 998244353;
const int N = 2e6+5;
template<typename T>inline void read(T &a)
{
    a = 0;
    int f = 1;
    char c = getchar();
    while(!isdigit(c))
    {
        if(c == '-')	f = -1;
        c = getchar();
    }
    while(isdigit(c))
        a = a * 10 + c - 48,c = getchar();
    a *= f;
}

template<typename T,typename ...L> inline void read(T &a,L &...l)
{
    read(a),read(l...);
}

vector<int> vc[N];

ll dp[2][N], a[N], ans;//fa - son, son - fa

int n, u, v, T;

void DFS(int u, int f) {
    if(a[u] > 0) {
        dp[0][u] = a[u], dp[1][u] = 0;
    }
    else {
        dp[0][u] = 0, dp[1][u] = -a[u];
    }
    for(auto it:vc[u]) {
        if(it == f) continue;
        DFS(it, u);
        ans = max(ans, dp[0][u] + dp[1][it] + max(a[it] - a[u], 0LL));
        dp[0][u] = max(dp[0][u], dp[0][it] + max(a[u] - a[it], 0LL));
        dp[1][u] = max(dp[1][u], dp[1][it] + max(a[it] - a[u], 0LL));
    }
    //cerr<<u<<' '<<dp[0][u]<<"!!\n";
}

int main() {
    read(T);
    while(T--) {
        read(n);
        ans = 0;
        for(int i = 1; i <= n; i++) {
            dp[0][i] = dp[1][i] = a[i] = 0;
            vc[i].clear();
        }
        for(int i = 1; i <= n; i++) {
            read(a[i]);
        }
        for(int i = 1; i < n; i++) {
            read(u, v);
            vc[u].emplace_back(v), vc[v].emplace_back(u);
        }
        DFS(1, 0);
        ans = max(ans, dp[0][1] + max(0LL, 0 - a[1]));
        ans = max(ans, dp[1][1] + max(0LL, a[1] - 0));
        printf("%lld\n", ans);
    }
}

/*
    start coding at:
    finish debugging at:
    stubid mistakes:
*/

/*
  吾日三省吾身：
  你排序了吗？
  你取模了吗？
  你用%lld输出long long 了吗？
  1LL<<x写对了吗？
  判断=0用了abs()吗？
  算组合数判了a<b吗？
  线段树build()了吗？
  .size()加了(signed)吗？
  树链剖分的DFS序是在第二次更新的吗？
  修改在询问前面吗？
  线段树合并到叶子结点return了吗？
  __builtin_ctz后面需要加ll吗？
  可撤销并查集真的要路径压缩吗？
*/
