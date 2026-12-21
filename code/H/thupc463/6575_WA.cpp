#include<bits/stdc++.h>
using namespace std;
using u32=unsigned;
using i64=long long;
using u64=unsigned long long;

const i64 INF=LLONG_MAX/4;

void solve() {
    i64 n;
    cin>>n;
    vector<vector<int>> g(n+1);
    vector<i64> a(n+1);
    for(int i=1;i<=n;i++) {
        cin>>a[i];
    }
    for(int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<i64> dp(n+1),add(n+1),sub(n+1);

    function<void(int,int)> dfs=[&](int u,int fa) {
        i64 maxadd=0,submaxadd=0,maxsub=0,submaxsub=0;
        for(auto v:g[u]) {
            if(v==fa)continue;
            dfs(v,u);
            dp[u]+=dp[v];
            if(add[v]>maxadd) {
                submaxadd=maxadd;
                maxadd=add[v];
            }else if(add[v]>submaxadd) {
                submaxadd=add[v];
            }
            if(sub[v]>maxsub) {
                submaxsub=maxsub;
                maxsub=sub[v];
            }else if(sub[v]>submaxsub) {
                submaxsub=sub[v];
            }
        }

        add[u]=submaxadd;
        maxadd-=submaxadd;
        sub[u]=submaxsub;
        maxsub-=submaxsub;
        i64 now=add[u]-sub[u];
        if(now<a[u]) {
            add[u]+=a[u]-now;
            maxadd=max(0ll,maxadd-(a[u]-now));
        }else if(now>a[u]) {
            sub[u]+=now-a[u];
            maxsub=max(0ll,maxsub-(now-a[u]));
        }
        i64 minn=min(maxadd,maxsub);
        add[u]+=minn;
        sub[u]+=minn;
        dp[u]+=maxadd+maxsub-2*minn;
    };

    dfs(1,0);
    cout<<dp[1]+add[1]+sub[1]<<'\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t=1;
    cin>>t;
    while(t--)
        solve();

    return 0;
}