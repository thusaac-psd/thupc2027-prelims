#include <bits/stdc++.h>
using namespace std;
#ifdef __unix__
#define gc getchar_unlocked
#define pc putchar_unlocked
#else
#define gc _getchar_nolock
#define pc _putchar_nolock
#endif
#define int long long//
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define repd(i,b,e) for(int i=(b);i>=(e);i--)
#define repi(x,it) for(auto it:x)
#define all(x) x.begin(),x.end()
inline int in(){
    int r=0;bool f=0;char c=gc();
    while(c<'0'||c>'9')f|=(c=='-'),c=gc();
    while(c>='0'&&c<='9')r=r*10+(c-'0'),c=gc();
    return f?-r:r;
}
inline void out(int x){
    if(x<0)pc('-'),x=-x;
    if(x<10)pc(x+'0');
    else out(x/10),pc(x%10+'0');
}
inline void getmax(int&x,int y){x=y>x?y:x;}
inline void getmin(int&x,int y){x=y<x?y:x;}
const int N=1e6+5;
const int M=1e9+7;
const int INF=1e18;
int mpow(int x,int a){int r=1;while(a){if(a&1)r=r*x%M;x=x*x%M,a>>=1;}return r;}
int fa[N];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int ans;int n,m;
struct E{int to,v;
operator int(){return to;}};
vector<E>G[N],iG[N];
int s,l;vector<int>Q;
bitset<N>tos,toq;
void dfs1(int x){
    if(tos[x])return;
    tos[x]=1;
    repi(G[x],it)dfs1(it);
}
void dfs2(int x){
    if(toq[x])return;
    toq[x]=1;
    repi(iG[x],it)dfs2(it);
}
struct EE{int u,v,w;};
vector<EE>nw;
signed main(){
    n=in(),m=in();
    rep(i,1,m){
        int x=in(),y=in(),w=in();
        G[x].push_back({y,w});
        iG[y].push_back({x,w});
    }
    s=in(),l=in();
    rep(i,1,l)Q.push_back(in());
    dfs1(s);repi(Q,it)dfs2(it);
    rep(i,1,n)for(auto[j,v]:G[i])
        if(tos[i]&&toq[j])nw.push_back({i,j,v});
    rep(i,1,n)fa[i]=i;
    int T=Q.front();
    repi(Q,it)
        fa[find(it)]=find(T);
    sort(all(nw),[](EE&x,EE&y){return x.w>y.w;});
    int ans=0;
    repi(nw,it){
        auto[u,v,w]=it;
        if(find(u)==find(v))ans+=w;
        fa[find(u)]=find(v);
    }
    out(ans);
    return 0;
}