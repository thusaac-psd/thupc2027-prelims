#include<bits/stdc++.h>
using namespace std;
int n,k;
const int N=2e3+10;
struct edge{
    int to,nex;
}e[N*2];
int head[N],cnt;
void add(int u,int v)
{
    e[++cnt]={v,head[u]};
    head[u]=cnt;
}
struct node{
    int x,id;
}a[N];
bool cmp(node x,node y)
{
    return x.x<y.x;
}
const int mod=1e9+7;
int ans;
int clr[2010][2010];
int dis[2010][2010];
void chk(int now,int fath,int rt,int p)
{
    if(dis[rt][now]==-1*k/2) p=now;
    clr[rt][now]=p;
    for(int i=head[now];i;i=e[i].nex)
    {
        int v=e[i].to;
        if(v==fath) continue;
        dis[rt][v]=dis[rt][now]+1;
        chk(v,now,rt,p);
    }
} 
vector<int>vc[N*N];
int vis[N][N];
int ccnt;
int cid[N][N];
int in[N*N],dp[N*N];
struct ppc{
    int c1,c2,x,y;
};
vector<ppc >pc;
void get_ans()
{
    ccnt=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(vis[i][j])
            {
                cid[i][j]=++ccnt;
                in[ccnt]=0;
                vc[ccnt].clear();
                dp[ccnt]=1;
                // cout<<i<<" "<<j<<" "<<ccnt<<endl;
            }
        }
    }
    for(auto v:pc)
    {
        vc[cid[v.c1][v.x]].push_back(cid[v.c2][v.y]);
        in[cid[v.c2][v.y]]++;
    }
    queue<int>q;
    for(int i=1;i<=ccnt;i++)
    {
        if(!in[i]) q.push(i);
    }
    while(!q.empty())
    {
        int u=q.front();q.pop();
        ans=(ans+dp[u])%mod;
        for(auto v:vc[u])
        {
            in[v]--;
            dp[v]=(dp[u]+dp[v])%mod;
            if(in[v]==0) q.push(v);
        }
    }
    ans-=ccnt;
    ans=(ans%mod+mod)%mod;
}
void solve()
{
    cin>>n>>k;
    cnt=0;ans=0;
    for(int i=1;i<=n;i++)
    {
        head[i]=0;
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++) vis[i][j]=0;
    }
    pc.clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        add(u,v);add(v,u);
    }
    for(int i=1;i<=n;i++)
    {
        cin>>a[i].x;
        a[i].id=i;
    }
    for(int i=1;i<=n;i++)
    {
        chk(i,0,i,0);
    }
    sort(a+1,a+1+n,cmp);
    for(int i=n;i>=1;i--)
    {
        for(int j=i-1;j>=1;j--)
        {
            int x=a[i].id,y=a[j].id;
            // cout<<x<<" "<<y<<" "<<dis[x][y]<<endl;
            if(a[i].x-a[j].x==dis[x][y]+k)
            {
                if(k>0||k%2!=0) ans++;
                else 
                {
                    int c1=clr[x][y],c2=clr[y][x];
                    // cout<<c1<<" "<<c2<<" "<<x<<" "<<y<<endl;
                    pc.push_back({c1,c2,x,y});
                    vis[c1][x]=vis[c2][y]=1;
                }
            }
        }
    }
    if(k<=0&&k%2==0) get_ans();
    cout<<(ans+n)%mod<<endl;
}
int main()
{
    int T;
    cin>>T;
    while(T--)
    {
        solve();
    }
    return 0;
}