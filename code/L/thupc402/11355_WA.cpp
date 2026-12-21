#include<bits/stdc++.h>
using namespace std;
const int N=2005,mod=1000000007;
template<class T>
void mo(T& x){
    x=(x>=mod?x-mod:x);
}
int n,k;
vector<int>e[N];
int a[N];
int p[N],rnk[N];
int dep[N];
void dfs(int u,int pre){
    dep[u]=dep[pre]+1;
    for(int v:e[u]){
        if(v==pre) continue;
        dfs(v,u);
    }
}
bool vis[N];
int dfs2(int u,int pre){
    int res=0;
    for(int v:e[u]){
        if(v==pre) continue;
        mo(res+=dfs2(v,u));
    }
    if(vis[u]) mo(res=(res<<1)+1);
    return res;
}
int dp[N];
int anc[N];
int st[N];
int tp;
void dfs3(int u,int pre,int k){
    st[++tp]=u;
    anc[u]=(k<tp?st[tp-k+1]:0);
    for(int v:e[u]){
        if(v==pre) continue;
        dfs3(v,u,k);
    }
    --tp;
}
int nxt[N];
int dfn[N],pos[N],siz[N];
int dfncnt;
int fa[N];
void dfs4(int u,int pre){
    int lst=0;
    fa[u]=pre;
    dfn[u]=++dfncnt;
    pos[dfncnt]=u;
    siz[u]=1;
    for(int v:e[u]){
        if(v==pre) continue;
        if(lst) nxt[lst]=v;
        lst=v;
        dfs4(v,u);
        siz[u]+=siz[v];
    }
}
int np[N];
void solve(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++)
        e[i].clear();
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for(int i=1;i<=n;i++)
        scanf("%d",&a[i]);
    for(int i=1;i<=n;i++)
        p[i]=i;
    sort(p+1,p+n+1,[](int x,int y) -> bool { return a[x]!=a[y]?a[x]<a[y]:x<y; });
    for(int i=1;i<=n;i++)
        rnk[p[i]]=i;
    int res=0;
    for(int i=1;i<=n;i++){
        int rt=p[i];
        dep[0]=-1;
        dfs(rt,0);
        for(int j=1;j<=n;j++)
            vis[j]=(rnk[j]>i&&a[rt]+k==a[j]-dep[j]);
        if(k>0||k%2!=0){
            for(int j=1;j<=n;j++)
                res+=vis[j];
            mo(++res);
            continue;
        }
        if(k==0){
            mo(++res);
            for(int v:e[rt])
                mo(res+=dfs2(v,rt));
            continue;
        }
        for(int j=1;j<=n;j++)
            nxt[j]=0;
        dfs3(rt,0,-(k/2));
        dfncnt=0;
        dfs4(rt,0);
        for(int j=1;j<=n;j++)
            dp[j]=0;
        mo(++res);
        for(int j=1;j<=n;j++)
            np[j]=j;
        sort(np+1,np+n+1,[](int x,int y) -> bool { return dep[x]==dep[y]?dfn[x]<dfn[y]:dep[x]<dep[y]; });
        // cout<<"Solve:"<<rt<<endl;
        // for(int j=1;j<=n;j++)
        //     cout<<"Sub:"<<j<<" "<<dfn[j]<<" "<<dfn[j]+siz[j]-1<<endl;
        for(int j=1;j<=n;j++){
            int u=np[j];
            if(!vis[u]) continue;
            mo(++dp[u]);
            // cout<<u<<" "<<dp[u]<<endl;
            if(!anc[u]) continue;
            int v=anc[u];
            // cout<<"Anc:"<<v<<endl;
            // for(int x:e[fa[v]])
            //     cout<<x<<" ";
            // cout<<endl;
            int l=dfn[v]+siz[v],r=dfn[fa[v]]+siz[fa[v]]-1;
            for(int o=l;o<=r;o++){
                int x=pos[o];
                // cout<<"Next:"<<u<<" "<<x<<endl;
                if(!vis[x]||dep[x]!=dep[u]) continue;
                mo(dp[x]+=dp[u]);
            }
            l=dfn[fa[v]],r=dfn[v]-1;
            // cout<<"Seg:"<<l<<" "<<r<<endl;
            for(int o=l;o<=r;o++){
                int x=pos[o];
                // cout<<"Next:"<<u<<" "<<x<<endl;
                if(!vis[x]||dep[x]<=dep[u]) continue;
                mo(dp[x]+=dp[u]);
            }
            l=dfn[v]+siz[v],r=dfn[fa[v]]+siz[fa[v]]-1;
            for(int o=l;o<=r;o++){
                int x=pos[o];
                // cout<<"Next:"<<u<<" "<<x<<endl;
                if(!vis[x]||dep[x]<=dep[u]) continue;
                mo(dp[x]+=dp[u]);
            }
        }
        int cur=1;
        for(int j=1;j<=n;j++){
            mo(res+=dp[j]);
            cur+=dp[j];
        }
        // cout<<"Now:"<<rt<<" "<<cur<<endl;
    }
    printf("%d\n",res);
}
int main(){
    int t;
    cin>>t;
    for(;t;--t) solve();
}