#include<bits/stdc++.h>
#define int long long
#define mod 1000000007
using namespace std;
int n;
vector<int> e[2000005];
int a[2000005];
int f1[2000005],f2[2000005];
void dfs(int now,int fa){
    for(int u:e[now]){
        if(u==fa) continue;
        dfs(u,now);
    }
    int A=max(0ll,a[now]);
    int B=max(0ll,-a[now]);
    f1[now]=f2[now]=0;
    for(int u:e[now]){
        if(u==fa) continue;
        int C=A-max(0ll,a[u]);
        int D=B-max(0ll,-a[u]);

        int F1=max(0ll,f1[u]-min(C,D));
        int F2=max(0ll,f2[u]-max(C,D));

        if(F1>f1[now]){
            f2[now]=f1[now];
            f1[now]=F1;
        }else if(F1>f2[now]){
            f2[now]=F1;
        }
        if(F2>f1[now]){
            f2[now]=f1[now];
            f1[now]=F2;
        }else if(F2>f2[now]){
            f2[now]=F2;
        }
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<n;i++){
        int x,y;cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1,1);
    // for(int i=1;i<=n;i++){
    //     cout<<i<<' '<<f1[i]<<' '<<f2[i]<<'\n';
    // }
    cout<<f1[1]+f2[1]+abs(a[1])<<'\n';

    for(int i=1;i<=n;i++){
        f1[i]=f2[i]=0;
        e[i].clear();
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int tt;cin>>tt;
    while(tt--) solve();
}
/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5

7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

*/