#include<bits/stdc++.h>
using namespace std;
#define pb push_back
int n;
const int mod=1e9+7;
void add(int &x,const int y){
    if((x+=y)>=mod)x-=mod;
}
int mul(int x,int y){
    return 1ll*x*y%mod;
}
#define N 2050
int p[N],val[N],vg[N],tt,b[N];
#define ll long long
ll dis[N][N],a[N],k;
vector<int>rd[N];
void dfs(int u,int fa,int rt){
    for(int v:rd[u]){
        if(v==fa)continue;
        dis[rt][v]=dis[rt][u]+1;
        dfs(v,u,rt);
    }
}
int chk(int x,int y){
    return (abs(a[x]-a[y])==k+1ll*dis[x][y]);
}
int dp[N],ans=0;
void Add(int x,int y){
    for(int i=x;i<=tt;i+=(i&-i))
        add(val[i],y);
}
int qry(int x){
    int s=0;
    for(int i=x;i;i&=(i-1))
        add(s,val[i]);
    return s;
}
void Dfs(int rt,int u,int fa){
    dp[u]=0;
    if(a[u]>=a[rt]&&a[u]-a[rt]==dis[u][rt]){
        if(u!=rt)
            add(dp[u],qry(b[u]-1));
        else dp[u]=1;
        Add(b[u],dp[u]),add(ans,dp[u]);
    }
    //cout<<u<<" "<<dp[u]<<endl;
    for(int v:rd[u]){
        if(v==fa)continue;
        Dfs(rt,v,u);
    }
    if(a[u]>=a[rt]&&a[u]-a[rt]==dis[u][rt]){
        Add(b[u],mod-dp[u]);
    }
}
int dfn[N],low[N],top[N],top1[N],up;
int st[N],tl,tot;
void Dfs1(int rt,int u,int fa){
    dfn[u]=low[u]=++tot;
    st[++tl]=u;
    if(tl>up)top[u]=st[tl-up];
    else top[u]=-1;
    if(tl>=up)top1[u]=st[tl-up+1];
    else top1[u]=-1;
    for(int v:rd[u]){
        if(v==fa)continue;
        Dfs1(rt,v,u);
        low[u]=low[v];
    }
    --tl;
}
struct Node{
    int id;
    ll v;
};
bool operator<(Node a,Node b){
    if(a.v==b.v)return a.id>b.id;
    return a.v>b.v;
}
int getcnt(int x){
    int s=qry(low[x]);
    add(s,mod-qry(dfn[x]-1));
    return s;
}
void slv(){
    ans=0;
    scanf("%d%lld",&n,&k);
    for(int i=1;i<=n;++i)
        rd[i].clear();
    for(int i=1;i<n;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        rd[x].pb(y),rd[y].pb(x);
    }
    for(int i=1;i<=n;++i)
        dis[i][i]=0,dfs(i,-1,i);
    for(int i=1;i<=n;++i)
        scanf("%lld",&a[i]);
    tt=0;
    for(int i=1;i<=n;++i)
        vg[++tt]=a[i];
    sort(vg+1,vg+tt+1);
    tt=unique(vg+1,vg+tt+1)-vg-1;
    for(int i=1;i<=n;++i)
        b[i]=lower_bound(vg+1,vg+tt+1,a[i])-vg;
    if(k!=0){
        ans=n;
        for(int i=1;i<n;++i)
            for(int j=i+1;j<=n;++j)
                if(abs(a[i]-a[j])==k+1ll*dis[i][j])
                    add(ans,1);
    }
    if(k>0||abs(k)>=2*n||(abs(k)&1)){
        printf("%d\n",ans);
        return ;
    }
    if(k<0){
        up=(-k)/2;
        for(int i=1;i<=n;++i){
            tot=0;
            Dfs1(i,i,-1);
            vector<Node>vc;
            for(int j=1;j<=n;++j){
                if(i==j)continue;
                if(chk(i,j)){
                    if(a[j]>a[i])vc.push_back(Node{j,a[j]});
                    else if(a[j]==a[i]&&j>i)vc.push_back(Node{j,a[j]});
                }
            }
            sort(vc.begin(),vc.end());
            tt=n;
            for(int j=1;j<=tt;++j)
                val[j]=0;
            for(auto v:vc){
                if(top[v.id]!=-1){
                    add(ans,getcnt(top[v.id]));
                    add(ans,mod-getcnt(top1[v.id]));
                }
                Add(dfn[v.id],1);
            }
        }
        printf("%d\n",ans);
        return ;
    }
    for(int i=1;i<=n;++i){
        //cout<<"rt="<<i<<endl;
        for(int j=1;j<=tt;++j)
            val[j]=0;
        Dfs(i,i,-1);
    }
    printf("%d\n",ans);
}
int main(){
    int t;cin>>t;
    while(t--)slv();
    return 0;
}