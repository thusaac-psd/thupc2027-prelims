#include<bits/stdc++.h>
using namespace std;
const int MAXN=2005;
const int MOD=1e9+7;
vector<int>adj[MAXN];
int dist[MAXN][MAXN];
long long a[MAXN];
bool visited[MAXN];
int n;
long long k;
void bfs(int start){
    for(int i=1;i<=n;++i){
        dist[start][i]=-1;
        visited[i]=false;
    }
    queue<int> q;
    q.push(start);
    dist[start][start]=0;
    visited[start]=true;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int v:adj[u])
            if(!visited[v])
                visited[v]=true,dist[start][v]=dist[start][u]+1,q.push(v);
    }
}
void solve(){
    if(!(cin>>n>>k)) return;
    for(int i=1;i<=n;++i) adj[i].clear();
    for(int i=0;i<n-1;++i){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for(int i=1;i<=n;++i) cin>>a[i];
    for(int i=1;i<=n;++i) bfs(i);
    long long ans=n;
    for(int i=1;i<=n;++i)
        for(int j=i+1;j<=n;++j)
            if(=llabs(a[i]-a[j])==(long long)dist[i][j]+k) ans++;
    cout<<ans%MOD<<"\n";
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if(cin>>t)
        while(t--)
            solve();
    return 0;
}
