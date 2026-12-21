#include<stdio.h>
#include<algorithm>
#include<functional>
#include<numeric>
#include<vector>
#include<tuple>
typedef long long ll;
constexpr int N{300000},M{300000};
template<int _N,int _M>
struct graph {
    struct edge {
        int v,w,t,next;
    };
    edge e[(_M<<1)+5];
    int en,last[_N+5];
    void clear(const int &n) {
        std::fill(last+1,last+n+1,0),en=0;
    }
    void add_edge(const int &u,const int &v,const int &w) {
        e[++en]={v,w,1,last[u]},last[u]=en;
        e[++en]={u,w,0,last[v]},last[v]=en;
    }
    constexpr int &operator()(const int &x) {
        return last[x];
    }
    constexpr edge &operator[](const int &x) {
        return e[x];
    }
};
template<int _N>
struct union_find {
    int fa[_N+5];
    void initialize(const int &n) {
        std::iota(fa+1,fa+n+1,1);
    }
    int getf(const int &x) {
        return fa[x]==x?x:fa[x]=getf(fa[x]);
    }
    void merge(const int &x,const int &y) {
        fa[getf(y)]=getf(x);
    }
};
graph<N,M> G;
int q[N+5];
int que[N+5],vis[N+5];
union_find<N> dsu;
int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    G.clear(n);
    for(int i=1;i<=m;i++) {
        int u,v,w;
        scanf("%d%d%d",&u,&v,&w);
        G.add_edge(u,v,w);
    }
    int s,l;
    scanf("%d%d",&s,&l);
    for(int i=1;i<=l;i++) {
        scanf("%d",q+i);
    }
    int qb{1},qe{1};
    std::fill(vis+1,vis+n+1,0);
    vis[s]=1,que[1]=s;
    while(qb<=qe) {
        int &u{que[qb++]};
        for(int i=G(u);i!=0;i=G[i].next) {
            if((G[i].t&1)!=1) {
                continue;
            }
            int &v{G[i].v};
            G[i].t|=2;
            if(!vis[v]) {
                vis[v]=1;
                que[++qe]=v;
            }
        }
    }
    qb=1,qe=l;
    std::fill(vis+1,vis+n+1,0);
    for(int i=1;i<=l;i++) {
        vis[q[i]]=1,que[i]=q[i];
    }
    while(qb<=qe) {
        int &u{que[qb++]};
        for(int i=G(u);i!=0;i=G[i].next) {
            if((G[i].t&1)!=0) {
                continue;
            }
            int &v{G[i].v};
            G[i].t|=2;
            if(!vis[v]) {
                vis[v]=1;
                que[++qe]=v;
            }
        }
    }
    ll ans{0};
    std::vector<std::tuple<int,int,int>> vec;
    for(int i=1;i<=m;i++) {
        if((G[(i<<1)-1].t&2)&&(G[i<<1].t&2)) {
            ans+=G[i<<1].w;
            vec.emplace_back(G[i<<1].w,G[i<<1].v,G[(i<<1)-1].v);
        }
    }
    std::sort(vec.begin(),vec.end(),std::greater<>());
    dsu.initialize(n);
    for(int i=1;i<=l-1;i++) {
        dsu.merge(q[i],q[i+1]);
    }
    for(auto &[w,u,v]:vec) {
        if(dsu.getf(u)!=dsu.getf(v)) {
            ans-=w,dsu.merge(u,v);
        }
    }
    printf("%lld\n",ans);
    return 0;
}