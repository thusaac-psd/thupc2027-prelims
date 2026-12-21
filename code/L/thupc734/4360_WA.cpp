#include<bits/stdc++.h>
using namespace std;
const int MAXN=2005;
const int MOD=1e9+7;
vector<int>adj[MAXN];
int dist[MAXN][MAXN];
long long a[MAXN];
bool vis[MAXN];
long long pow2[MAXN];
int n;
long long k;
void bfs(int start){
    for(int i=1;i<=n;++i){
        dist[start][i]=-1;
        vis[i]=false;
    }
    queue<int>q;
    q.push(start);
    dist[start][start]=0;
    vis[start]=true;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int v:adj[u])
            if(!vis[v]){
                vis[v]=true;
                dist[start][v]=dist[start][u]+1;
                q.push(v);
            }
    }
}
inline bool ok(int i,int j){
    return llabs(a[i]-a[j])==(long long)dist[i][j]+k;
}
void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;++i) adj[i].clear();
    for(int i=0;i<n-1;++i){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=n;++i)bfs(i);
    long long ans=0;
    for(int s=1;s<=n;++s) {
        vector<int>cur;
        cur.push_back(s);
        for(int t=s+1;t<=n;++t){
            bool can=true;
            for(int p:cur)
                if(!ok(p,t)){
                    can=false;
                    break;
                }
            if(can) cur.push_back(t);
        }
        int m=cur.size();
        ans=(ans+pow2[m]-1)%MOD;
    }
    cout<<ans%MOD<<'\n';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    pow2[0]=1;
    for(int i=1;i<MAXN;++i) pow2[i]=pow2[i-1]*2%MOD;
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}