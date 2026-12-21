#include<iostream>
using namespace std;
#define int long long
const int maxn=2010;
const int mod=1e9+7;
int n,k,h,rt;
int a[maxn],head[maxn],to[maxn*2],nxt[maxn*2],tot;
int path[maxn],cnt[maxn];
inline void add(int u,int v){
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}
inline bool choose(int u,int dep){
    if(a[u]<a[rt]||(a[u]==a[rt]&&u<=rt)) return 0;
    return a[u]-a[rt]==dep+k;
}
inline int count(int u,int fa,int dep){
    int res=choose(u,dep);
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        res+=count(v,u,dep+1);
    }
    return res;
}
inline int dfs(int u,int fa,int dep){
    path[dep]=u;
    cnt[u]=0;
    int same=1,way=1;
    if(choose(u,dep)){
        if(h==0){
            same=way=2;
        }
        else{
            int tmp=path[dep-h+1];
            ++cnt[tmp];
        }
    }
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        int sub=dfs(v,u,dep+1);
        int choice=cnt[v]+1;
        way=(way*choice+same*sub)%mod;
        same=same*choice%mod;
    }
    return (way+mod-1)%mod;
}
signed main(){
    int T;
    scanf("%lld",&T);
    while(T--){
        scanf("%lld%lld",&n,&k);
        tot=0;
        for(int i=1;i<=n;i++) head[i]=0;
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%lld%lld",&u,&v);
            add(u,v);
            add(v,u);
        }
        for(int i=1;i<=n;i++) scanf("%lld",a+i);
        int ans=n;
        if(k>0||k%2!=0){
            for(rt=1;rt<=n;rt++)
                ans+=count(rt,0,0);
        } else{
            h=-k/2;
            if(2*h<n){
                for(rt=1;rt<=n;rt++){
                    ans+=dfs(rt,0,0);
                    if(ans>=mod) ans-=mod;
                }
            }
        }
        printf("%lld\n",ans);
    }
    return 0;
}