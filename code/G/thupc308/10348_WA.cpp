#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

typedef long long ll;
typedef vector<int> vi;
#define eb emplace_back
#define RG(x) x.begin(),x.end()
const int N=3e5+5;const ll inf=1e9+1;
int n,m,s;

const int E=6e5+5;
int dx,eu[E],ev[E],od[E];ll ew[E];
vi G[N];int ct[N];bool iq[N],mk[E];
inline void link(int u,int v,ll w){
    // printf("%d %d %lld\n",u,v,w);
    dx++;
    eu[dx]=u;ev[dx]=v;ew[dx]=w;
    G[u].eb(dx);//G[v].eb(dx);
}
queue<int>Q;
inline void mark(int e){
    mk[e]=1;
    for(int u:{eu[e],ev[e]}){
        if(++ct[u]==G[u].size()-1)Q.emplace(u);
    }
}
inline void flush(){
    while(!Q.empty()){
        int u=Q.front();Q.pop();
        if(ct[u]!=G[u].size()-1)continue;
        for(int i:G[u])if(!mk[i])mark(i);
    }
}
int dc,dn[N],lw[N],tp,sk[N],cl[N];bool is[N];
void tj(int u,int f){
    lw[u]=dn[u]=++dc;is[sk[++tp]=u]=1;
    for(int i:G[u])
        if(int v=ev[i];!dn[v]){tj(v,u);lw[u]=min(lw[u],lw[v]);}
        else lw[u]=min(lw[u],dn[v]);
    if(dn[u]==lw[u]){
        while(is[u]){int v=sk[tp--];cl[v]=u;is[v]=0;}
    }
}
int ds[N];
inline int fd(int x){for(;x^ds[x];x=ds[x]=ds[ds[x]]);return x;}
inline void main(){
    scanf("%d%d",&n,&m);
    for(int u,v,w;m--;){
        scanf("%d%d%d",&u,&v,&w);
        link(u,v,w);
    }
    int s,l;
    scanf("%d%d",&s,&l);
    link(0,s,0);
    for(int t;l--;){
        scanf("%d",&t);
        link(t,0,inf);
    }
    // puts("");////
    tj(s,-1);
    vector<tuple<int,int,ll>>E;
    for(int i=1;i<=dx;i++)if(cl[eu[i]]==cl[s]&&cl[ev[i]]==cl[s])
        E.emplace_back(eu[i],ev[i],ew[i]);
    dx=0;
    for(int u=0;u<=n;u++)G[u].clear();
    // for(int i=0;i<=n;i++)printf("%d ",lw[i]);puts("");
    // for(auto[u,v,w]:E)printf("%d %d %lld\n",u,v,w);
    for(auto[u,v,w]:E)link(u,v,w),G[v].eb(dx);
    iota(od+1,od+dx+1,1);
    sort(od+1,od+dx+1,[&](int i,int j){return ew[i]>ew[j];});
    iota(ds,ds+n+1,0);
    ll Val=0;
    for(int o=1;o<=dx;o++){
        int i=od[o];
        int u=eu[i],v=ev[i],w=ew[i];
        if(fd(u)==fd(v))continue;
        ds[fd(u)]=fd(v);
        Val+=w;
    }
    printf("%lld\n",accumulate(ew+1,ew+dx+1,0ll)-Val);
    // sort(od+1,od+dx+1,[&](int i,int j){return ew[i]>ew[j];});
    // for(int o=1;o<=dx;o++){

    // }
    // for(int i=0;i<=n;i++)if(G[i].size()==1)Q.emplace(i);
    // flush();
    // ll cost=0;
    // for(int o=1;o<=dx;o++){
    //     int e=od[o];
    //     if(mk[e])continue;
    //     cost+=ew[e];
    //     mark(e);
    //     flush();
    // }
    // printf("%lld\n",cost);
}

}bool Med;int main(){
#ifdef IO
    freopen("G4.in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef TM
    atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#endif
    MAOJUN::main();
    return 0;
}