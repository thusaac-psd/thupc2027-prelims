#include<cstdio>
#include<vector>
#include<cassert>
#include<cstring>
#include<iostream>
#include<algorithm>
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef __int128_t INT;
typedef pair<int,int> PII;
const int N=2009,P=1e9+7;
int n,k,l,a[N],dis[N][N]; vector<int> e[N];
int rt,res;
void get_dis(int u,int p,int *d){
    d[u]=p?d[p]+1:0;
    for(int &v:e[u]) if(v^p) get_dis(v,u,d);
}
bool vld(int i,int j){
    return abs(a[i]-a[j])==dis[i][j]+k;
}
void upd(int &a,int b){
    (a+=b)>=P&&(a-=P);
}
namespace solve_k0{
    int f[N];
    void dfs_k0(int u,int p){
        f[u]=0;
        for(int &v:e[u]) if(v^p) dfs_k0(v,u),upd(f[u],f[v]);
        if(p&&vld(rt,u)&&a[u]>a[rt]) f[u]=(2*f[u]+1)%P;
    }
    int solve(){
        dfs_k0(rt,0);
        return f[rt];
    }
}
int f[N],nd[N],hv[N],hvv[N][2],del[N][2];
void dfs(int u,int p,int d){
    nd[d]=u;
    hv[u]=hvv[u][0]=hvv[u][1]=del[u][0]=del[u][1]=0;
    if(vld(u,rt)&&a[u]!=a[rt]&&d>=-k/2){
        // printf("vld %d\n",u);
        hvv[nd[d+k/2]][a[u]>a[rt]]++;
    }
    if(d>=l&&vld(u,rt)&&a[u]>=a[rt]) hv[nd[d-l]]+=u>rt||d!=-k;
    int tmp[2]={1,0},t2[2]={1,0},one=1;
    for(int &v:e[u]) if(v^p){
        dfs(v,u,d+1);
        for(int o:{0,1}) hvv[u][o]+=hvv[v][o];
        tmp[1]=((LL)tmp[0]*f[v]+(LL)tmp[1]*(hv[v]+1))%P;
        tmp[0]=(LL)tmp[0]*(hv[v]+1)%P;
        t2[1]=((LL)t2[0]*(hvv[v][1]-del[v][1])+(LL)t2[1]*(hv[v]+1))%P;
        t2[0]=(LL)t2[0]*(hv[v]+1)%P;
        one+=hvv[v][1]-del[v][1]+hv[v];
    }
    f[u]=((LL)tmp[1]+t2[1]+t2[0]-one+P)%P;
    // printf("f %d %d\n",u,f[u]);
    // printf("%d %d\n",u,hvv[u][0]);
    if(d==-k/2){
        // printf("rt %d %d\n",rt,u);
        static int g[2][2],tmp[2][2];
        memset(g,0,sizeof(g)); g[0][0]=1;
        int one=1;
        for(int &v:e[u]) if(v^p){
            // printf("--%d %d %d %d\n",v,hv[v],hvv[v][0],del[v][0]);
            memcpy(tmp,g,sizeof(g));
            memset(g,0,sizeof(g));
            for(int a:{0,1}) for(int b:{0,1}){
                g[a][b]=(g[a][b]+(LL)tmp[a][b]*(hv[v]+1))%P;
                if(!a) g[1][b]=(g[1][b]+(LL)tmp[0][b]*(hvv[v][0]-del[v][0]))%P;
                if(!b) g[a][1]=(g[a][1]+(LL)tmp[a][0]*f[v])%P;
            }
            one=((LL)one+hv[v]+hvv[v][0]-del[v][0]+f[v]+P)%P;
        }
        for(int a:{0,1}) for(int b:{0,1}) upd(res,g[a][b]);
        upd(res,P-one);
        // if(rt==5) printf("u %d %d\n",u,res);
        memset(g,0,sizeof(g)); g[0][0]=1;
        for(int &v:e[u]) if(v^p){
            memcpy(tmp,g,sizeof(g));
            memset(g,0,sizeof(g));
            // printf("--%d %d %d %d\n",v,hv[v],hvv[v][1],del[v][1]);
            for(int b:{0,1}){
                g[1][b]=(g[1][b]+(LL)tmp[1][b]*(hv[v]+1))%P;
                g[1][b]=(g[1][b]+(LL)tmp[0][b]*hv[v])%P;
                g[0][b]=(g[0][b]+tmp[0][b])%P;
            }
            for(int a:{0,1}) g[a][1]=(g[a][1]+(LL)tmp[a][0]*(hvv[v][1]-del[v][1]))%P;
        }
        upd(res,g[1][1]);
        memset(g,0,sizeof(g)); g[0][0]=1;
        for(int &v:e[u]) if(v^p){
            memcpy(tmp,g,sizeof(g));
            memset(g,0,sizeof(g));
            for(int a:{0,1}) for(int b:{0,1}){
                g[a][b]=(g[a][b]+(LL)tmp[a][b]*(hv[v]+1))%P;
                if(!a) g[1][b]=(g[1][b]+(LL)tmp[a][b]*(hvv[v][0]-del[v][0]))%P;
                if(!b) g[a][1]=(g[a][1]+(LL)tmp[a][b]*(hvv[v][1]-del[v][1]))%P;
            }
        }
        // if(g[1][1]) printf("%d %d %d\n",rt,u,g[1][1]);
        upd(res,g[1][1]);
    }
}
void solve(){
    scanf("%d%d",&n,&k); res=n;
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1,a,b;i<n;i++) scanf("%d%d",&a,&b),e[a].push_back(b),e[b].push_back(a);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=n;i++) get_dis(i,0,dis[i]);
    if(k>0||(k&1)){
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) res+=vld(i,j);
        printf("%d\n",res);
        return;
    }
    if(!k){
        for(rt=1;rt<=n;rt++){
            res=(res+solve_k0::solve())%P;
        }
        printf("%d\n",res);
        return;
    }
    for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) res+=vld(i,j);
    l=-k/2-1;
    for(rt=1;rt<=n;rt++){
        // printf("%d %d\n",rt,res);
        // if(rt^7) continue;
        dfs(rt,0,0);
        // break;
    }
    printf("%d\n",res);
}
int main(){
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    int T; scanf("%d",&T);
    while(T--) solve();
    return 0;
}