#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9+7;
const int maxn = 2e3+114;
int n,a[maxn];
int m,b[maxn];//a 离散化后的结果
int k;
int dis[maxn][maxn];
vector<int> E[maxn];
void dfs1(int u,int fa,int root){
    for(int v:E[u]){
        if(v!=fa){
            dis[root][v]=dis[root][u]+1;
            dfs1(v,u,root);
        }
    }
}
//k <- k*-1
int fa[maxn];
void dfs2(int u){
    for(int v:E[u]){
        if(v==fa[u]) continue;
        fa[v]=u;
        dfs2(v);
    }
}
int A[maxn];//a[i] 离散化后的结果
int sub[maxn][maxn];
int isub[maxn][maxn];
//当 k=0 时不处理 sub 和 isub
int ans;
int inv[maxn];
int qpow(int a,int b){
    if(b==0) return 1;
    if(b==1) return a;
    int res=qpow(a,b>>1);
    res=res*res%mod;
    if(b&1) res=res*a%mod;
    return res;
}
void dfs3(int u,int lst,int id,int add,int sum){
    //id,add 描述当前的 val
    ///sum 表示前面过来的方案数
    if((add>0&&id==m)||sum==0) return ;
    if(id<m&&add==b[id+1]-b[id]){
        id++;
        add=0;
    }
    //在此结束
    int cnt=1;
    int s=0;
    if(add==0){
        for(int v:E[u]){
            if(v!=lst) cnt=cnt*((fa[v]==u?sub[v][id]:isub[u][id])+1)%mod,s+=(fa[v]==u?sub[v][id]:isub[u][id]);
        } 
        if(k==0&&A[u]==id) cnt=cnt*2%mod,s++;
        if(lst!=0) ans=(ans+sum*(cnt+mod-1))%mod;   
        else if(cnt>=2){
            ans=(ans+sum*(cnt+mod-s-1))%mod;
        }
    }
    //向儿子扩展
    for(int v:E[u]){
        if(v!=lst){
            if(add==0) cnt=cnt*inv[(fa[v]==u?sub[v][id]:isub[u][id])+1]%mod;
            dfs3(v,u,id,add+1,sum*(cnt+mod-(lst==0?1:0))%mod);//如果是起点那么必须选一个
            if(add==0) cnt=cnt*((fa[v]==u?sub[v][id]:isub[u][id])+1)%mod;
        }
    }
}
int use[maxn];
void work(){
    cin>>n>>k;
    k*=-1;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=n;i++) dfs1(i,0,i);
    if(k<0||k%2==1){
        ans=(ans+n)%mod;
        for(int i=1;i<=n;i++){
            for(int j=1;j<i;j++){
                if(abs(a[i]-a[j])+k==dis[i][j]) ans++;
            }
        }
        ans%=mod;
        cout<<ans<<"\n";
    }else{
        dfs2(1);
        for(int i=1;i<=n;i++) b[++m]=a[i];
        sort(b+1,b+m+1);
        m=unique(b+1,b+m+1)-b-1;
        for(int i=1;i<=n;i++){
            A[i]=lower_bound(b+1,b+m+1,a[i])-b;
        }
        if(k!=0){
            //处理 sub 和 isub
            for(int i=1;i<=n;i++){
                if(k/2-1<=n){
                    int u=i;
                    for(int j=1;j<=k/2-1;j++) u=fa[u];
                    if(u!=0){
                        sub[u][A[i]]++;
                    }
                    u=fa[u];
                    if(u!=0){
                        isub[u][A[i]]--;
                    }                    
                }
            }
            for(int i=1;i<=n;i++){
                for(int j=1;j<=n;j++){
                    if(dis[i][j]==k/2){
                        isub[i][A[j]]++;
                    }
                }
            }
        }
        //单点的单独算
        ans=(ans+n)%mod;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(dis[i][j]==k/2) use[A[j]]=1;
            }
            for(int j=1;j<=m;j++){
                if(use[j]==1) dfs3(i,0,j,0,1);
            }
            for(int j=1;j<=m;j++) use[j]=0;
        }  
        cout<<ans<<"\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(int i=1;i<maxn;i++) inv[i]=qpow(i,mod-2);
    int t;
    cin>>t;
    while(t--){
        work();
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                sub[i][j]=isub[i][j]=0;
                dis[i][j]=0;
            }
            use[i]=0;
            E[i].clear();
            a[i]=A[i]=b[i]=0;
            fa[i]=0;
        }
        ans=0;
        m=0;
    }
    return 0;
}