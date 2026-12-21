#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn=2e6+7;
int t,n,tot;
int a[maxn];
struct node{
    int val,ls,rs,dis;
}ts[maxn<<1];
struct trnode{
    int id,add;
};
vector<int> e[maxn];

void init(){
    tot=0;
    for(int i=0;i<=n;i++) e[i].clear();
    return ;
}

inline int creat(int x){
    ts[++tot]=(node){x,0,0,1};
    return tot;
}

int merge(int x,int y){
    if(!x||!y) return x+y;
    if(ts[x].val>ts[y].val) swap(x,y);
    ts[x].rs=merge(ts[x].rs,y);
    if(ts[ts[x].ls].dis<ts[ts[x].rs].dis) swap(ts[x].ls,ts[x].rs);
    ts[x].dis=ts[ts[x].rs].dis+1;
    return x;
}

//y原来只用其中两项啊 

trnode dfs(int u,int fa){
    int xz=max(a[u],0ll); 
    trnode res={creat(xz),0};
    res.id=merge(creat(xz),res.id);
    for(int v:e[u]){
        if(v==fa) continue;
        trnode nxt=dfs(v,u);
        int d=a[v]-a[u],p=ts[nxt.id].ls;
        ts[nxt.id].val-=max(0ll,d);
        ts[p].val-=min(0ll,d);
        res.id=merge(res.id,nxt.id);
        res.id=merge(ts[res.id].ls,ts[res.id].rs);
        res.id=merge(ts[res.id].ls,ts[res.id].rs);
    }
    if(!u){
        res.add=ts[res.id].val;
        res.id=merge(ts[res.id].ls,ts[res.id].rs);
        res.add+=ts[res.id].val;
    }
    return res;
}

signed main(){
    scanf("%lld",&t);
    while(t--){
        scanf("%lld",&n),init();
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
        for(int i=1,x,y;i<n;i++){
            scanf("%lld%lld",&x,&y);
            e[x].push_back(y),e[y].push_back(x);
        }
        e[0].push_back(1);
        int ans=dfs(0,-1).add;
        printf("%lld\n",ans);
    }
    return 0;
}