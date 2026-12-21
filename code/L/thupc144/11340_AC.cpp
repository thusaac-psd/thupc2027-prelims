#include<bits/stdc++.h>
using namespace std;
const int NR=2e3+10;
#define int long long
const int MOD=1e9+7;
int n,k,d,a[NR],f[NR],fa[NR][15],c1[NR],c2[NR],dep[NR],flag[NR],ans;
vector<int>g[NR],son[NR];
#define pb emplace_back
void add(int &x,int y){x=(x+y)%MOD;}
void sub(int &x,int y){x=(x-y%MOD+MOD)%MOD;}

void dfs1(int id,int fath){
    fa[id][0]=fath;
    for(int i=1;i<=11;i++)fa[id][i]=fa[fa[id][i-1]][i-1];
    for(int x:g[id])
        if(x!=fath)dep[x]=dep[id]+1,dfs1(x,id);
}

int pre[NR],suf[NR],pres[NR],sufs[NR];
void dfs2(int id,int fath){
    int cnt=0;
    son[id].pb(0);
    for(int x:g[id])
        if(x!=fath)dfs2(x,id),son[id].pb(x),cnt++,c2[id]+=c2[x];
    pre[0]=suf[cnt+1]=1;pres[0]=sufs[cnt+1]=0;
    for(int i=1;i<=cnt;i++)pre[i]=pre[i-1]*(c1[son[id][i]]+1)%MOD,pres[i]=pres[i-1]+c1[son[id][i]];
    for(int i=cnt;i>=1;i--)suf[i]=suf[i+1]*(c1[son[id][i]]+1)%MOD,sufs[i]=sufs[i+1]+c1[son[id][i]];
    for(int i=1;i<=cnt;i++)add(f[id],c2[son[id][i]]*(pre[i-1]*suf[i+1]%MOD/*-pres[i-1]-sufs[i+1]*/-1)%MOD);
    int res=1;
    for(int i=1;i<=cnt;i++)res=res*(c1[son[id][i]]+1)%MOD;
    res--;
    for(int i=1;i<=cnt;i++)sub(res,c1[son[id][i]]);
    add(f[id],res);
    for(int i=1;i<=cnt;i++)add(f[id],f[son[id][i]]*pre[i-1]%MOD*suf[i+1]);
}
void dfs3(int id,int fath){
    if(flag[id]){
        f[id]=1;
        for(int x:g[id])
            if(x!=fath)dfs3(x,id),add(f[id],f[x]*2);
    }
    else{
        f[id]=0;
        for(int x:g[id])
            if(x!=fath)dfs3(x,id),add(f[id],f[x]);
    }
}

int jump(int x,int d){
    if(d>n)return 0;
    for(int i=0;i<=11;i++)
        if((d>>i)&1)x=fa[x][i];
    return x;
}
void solve(){
    cin>>n>>k;ans=0;
    for(int i=1,x,y;i<n;i++)
        cin>>x>>y,g[x].pb(y),g[y].pb(x);
    for(int i=1;i<=n;i++)cin>>a[i];
    memset(fa,0,sizeof(fa));
    if(!k){
        for(int i=1;i<=n;i++){
            dep[i]=0;dfs1(i,0);
            add(ans,1);
            memset(f,0,sizeof(f));
            for(int j=1;j<=n;j++)
                if((a[i]>a[j]||(a[i]==a[j]&&i>j))&&a[j]+dep[j]==a[i])flag[j]=1;
                else flag[j]=0;
            dfs3(i,0);
            add(ans,f[i]);
        }
        cout<<ans<<'\n';
        for(int i=1;i<=n;i++)g[i].clear(),f[i]=0;
        return;
    }
    if(k<0&&(-k)%2==0)d=(-k)/2;
    else d=-1;
    for(int i=1;i<=n;i++){
        dep[i]=0;dfs1(i,0);
        add(ans,1);
        memset(f,0,sizeof(f));
        memset(c1,0,sizeof(c1));//d-1
        memset(c2,0,sizeof(c2));//\le d
        for(int j=1;j<=n;j++)
            if((a[i]>a[j]||(a[i]==a[j]&&i>j))&&a[j]+dep[j]==a[i]-k){
                flag[j]=1;add(ans,1);
                if(d>0){
                    c1[jump(j,d-1)]++;
                    c2[jump(j,d)]++;
                }
            }
            else flag[j]=0;
        dfs2(i,0);
        // for(int j=1;j<=n;j++)cout<<flag[j]<<' ';cout<<'\n';
        // for(int j=1;j<=n;j++)cout<<f[j]<<' ';cout<<'\n';
        // cout<<ans<<'\n';
        add(ans,f[i]);
        for(int j=1;j<=n;j++)son[j].clear();
    }
    cout<<(ans%MOD+MOD)%MOD<<'\n';
    for(int i=1;i<=n;i++)g[i].clear();
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
    return 0;
}