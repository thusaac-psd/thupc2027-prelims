#include<bits/stdc++.h>
using namespace std;
const int MAXN=2005;
const int MOD=1e9+7;
vector<int>adj[MAXN];
int dist[MAXN][MAXN];
long long a[MAXN];
bool vis[MAXN];
bool ok[MAXN][MAXN];
int n;
long long k;
long long ans;

void bfs(int start)
{
    for(int i=1;i<=n;++i)
    {
        dist[start][i]=-1;
        vis[i]=false;
    }
    queue<int>q;
    q.push(start);
    dist[start][start]=0;
    vis[start]=true;
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        for(int v:adj[u])
        {
            if(!vis[v])
            {
                vis[v]=true;
                dist[start][v]=dist[start][u]+1;
                q.push(v);
            }
        }
    }
}

void dfs(int pos,vector<int>&cur)
{
    ans++;
    for(int t=pos+1;t<=n;++t)
    {
        bool can=true;
        for(int p:cur)
        {
            if(!ok[p][t])
            {
                can=false;
                break;
            }
        }
        if(can)
        {
            cur.push_back(t);
            dfs(t,cur);
            cur.pop_back();
        }
    }
}

void solve()
{
    cin>>n>>k;
    for(int i=1;i<=n;++i)adj[i].clear();
    for(int i=0;i<n-1;++i)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=n;++i)bfs(i);
    for(int i=1;i<=n;++i)
    {
        for(int j=1;j<=n;++j)
        {
            long long d=llabs(a[i]-a[j]);
            long long rhs=1LL*dist[i][j]+k;
            ok[i][j]=(d==rhs);
        }
    }
    ans=0;
    for(int s=1;s<=n;++s)
    {
        vector<int>cur;
        cur.push_back(s);
        dfs(s,cur);
    }
    cout<<ans%MOD<<'\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--)solve();
    return 0;
}
