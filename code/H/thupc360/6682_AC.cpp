#include<bits/stdc++.h>
using namespace std;
int Tc;
#define N 4000005
int n,a[N];
typedef long long ll;
ll dis[N];
int vis[N];
vector<int>T[N];
void dfs1(int x){
    for(int v:T[x])if(!vis[v]){
        vis[v]=1,dis[v]=dis[x]+abs(a[x]-a[v]);
        dfs1(v);
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>Tc;
    while(Tc--){
        cin>>n;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=n+1;i<=n*2;i++)a[i]=0;
        for(int i=1;i<=n*2;i++)vis[i]=0,T[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            T[u].push_back(v);
            T[v].push_back(u);
        }
        for(int i=1;i<=n;i++)T[i].push_back(i+n),T[i+n].push_back(i);
        dis[1]=0;
        dfs1(1);
        int S=1;
        for(int i=1;i<=n*2;i++)if(dis[i]>dis[S])S=i;
        for(int i=1;i<=n*2;i++)vis[i]=0;
        dis[S]=0;
        dfs1(S);
        int T=1;
        for(int i=1;i<=n*2;i++)if(dis[i]>dis[T])T=i;
        printf("%lld\n",dis[T]/2);
    }
    return 0;
}