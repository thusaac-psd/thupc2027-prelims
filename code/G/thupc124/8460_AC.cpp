#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 800004
int n,m,a[N],b[N],s,t[N],k;ll c[N],cy;
int mk[N];
vector<int> v[N],rv[N];
int q[N],ql,qr;
bool vis[N];
int pa[N];
int find(int p){return pa[p]==p?p:pa[p]=find(pa[p]);}
struct edge{int u,v;ll w;}e[N];int L;
inline bool cmp(const edge&s,const edge&t){return s.w>t.w;}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;++i){
        scanf("%d%d%lld",&a[i],&b[i],&c[i]);
        v[a[i]].push_back(b[i]);
        rv[b[i]].push_back(a[i]);
    }
    scanf("%d%d",&s,&k);
    for(int i=1;i<=k;++i)scanf("%d",&t[i]);
    for(int i=1;i<=n;++i)vis[i]=0;
    ql=1,qr=0;
    q[++qr]=s;vis[s]=1;
    while(ql<=qr){
        int t=q[ql++];
        for(int i:v[t])if(!vis[i]){
            vis[i]=1,q[++qr]=i;
        }
    }
    for(int i=1;i<=n;++i)if(vis[i])++mk[i];
    for(int i=1;i<=n;++i)vis[i]=0;
    ql=1,qr=0;
    for(int i=1;i<=k;++i)q[++qr]=t[i],vis[t[i]]=1;
    while(ql<=qr){
        int t=q[ql++];
        for(int i:rv[t])if(!vis[i]){
            vis[i]=1,q[++qr]=i;
        }
    }
    for(int i=1;i<=n;++i)if(vis[i])++mk[i];
    for(int i=1;i<=n;++i){
        if(mk[i]==2)mk[i]=1;
        else mk[i]=0;
    }
    for(int i=1;i<=n;++i)pa[i]=i;
    for(int i=2;i<=k;++i){
        int uu=find(t[1]),vv=find(t[i]);
        if(uu!=vv)pa[uu]=vv;
    }
    L=0;
    for(int i=1;i<=m;++i){
        if(mk[a[i]]&&mk[b[i]])cy+=c[i],e[++L]={a[i],b[i],c[i]};
    }
    sort(e+1,e+L+1,cmp);
    for(int i=1;i<=L;++i){
        int uu=find(e[i].u),vv=find(e[i].v);
        if(uu!=vv)pa[uu]=vv,cy-=e[i].w;
    }
    printf("%lld\n",cy);
    return 0;
}