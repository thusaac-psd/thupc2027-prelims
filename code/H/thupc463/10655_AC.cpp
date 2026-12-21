#include<bits/stdc++.h>
using namespace std;
using u32=unsigned;
using i64=long long;
using u64=unsigned long long;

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
    vector<i64> add(n+1),sub(n+1),far(n+1),badfar(n+1);

    function<void(int,int)> dfs=[&](int u,int fa) {
        i64 maxfar=0,submaxfar=0,farcnt=0;
        for(auto v:g[u]) {
            if(v==fa)continue;
            dfs(v,u);
            if(a[u]>0) {
                sub[v]=max(0ll,sub[v]-a[u]);
            }else {
                add[v]=max(0ll,add[v]+a[u]);
            }
            badfar[v]+=min(add[v],sub[v]);
            far[v]+=max(add[v],sub[v])-min(add[v],sub[v]);

            if(far[v]+badfar[v]>maxfar) {
                submaxfar=maxfar;
                maxfar=far[v]+badfar[v];
                farcnt=far[v];
            }else if(far[v]>submaxfar) {
                submaxfar=far[v]+badfar[v];
            }
        }

        add[u]=sub[u]=submaxfar;
        if(a[u]>0) {
            sub[u]+=a[u];
        }else {
            add[u]-=a[u];
        }
        far[u]=min(maxfar-submaxfar,farcnt);
        badfar[u]=max(maxfar-submaxfar-farcnt,0ll);
        add[u]+=badfar[u];
        sub[u]+=badfar[u];
        badfar[u]=0;
    };

    dfs(1,0);
    cout<<add[1]+sub[1]+far[1]+badfar[1]*2<<'\n';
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
/*
1
7
0 0 1 0 1 0 1
1 2 2 3 1 4 4 5 1 6 6 7
 */
/*
1
4
0 0 1 1
1 2
2 3
2 4
 */