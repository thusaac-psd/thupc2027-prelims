#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int MAXN=3e5+5;
struct Edge {
    int u,v,w;
    friend bool operator<(Edge x,Edge y) {return x.w>y.w;}
}E[MAXN];
int fa[MAXN];
int fin(int x) {return fa[x]==x?x:fa[x]=fin(fa[x]);}
int n,m,k,S,T[MAXN];
vector<int> G1[MAXN],G2[MAXN];
bool vis1[MAXN],vis2[MAXN];
bool check(int x) {return vis1[x]&&vis2[x];}
queue<int> Q;
signed main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;++i) {
        cin>>E[i].u>>E[i].v>>E[i].w;
        G1[E[i].u].emplace_back(E[i].v);
        G2[E[i].v].emplace_back(E[i].u);
    }
    cin>>S>>k;
    for(int i=1;i<=k;++i) cin>>T[i];
    Q.push(S),vis1[S]=1;
    while(!Q.empty()) {
        int u=Q.front();Q.pop();
        for(auto v:G1[u]) {
            if(!vis1[v]) {
                vis1[v]=1;
                Q.push(v);
            }
        }
    }
    for(int i=1;i<=k;++i) Q.push(T[i]),vis2[T[i]]=1;
    while(!Q.empty()) {
        int u=Q.front();Q.pop();
        for(auto v:G2[u]) {
            if(!vis2[v]) {
                vis2[v]=1;
                Q.push(v);
            }
        }
    }
    for(int i=1;i<=n;++i) fa[i]=i;
    for(int i=2;i<=k;++i) fa[T[i]]=T[1];
    sort(E+1,E+1+m);
    LL ans=0;
    for(int i=1;i<=m;++i) {
        if(check(E[i].u)&&check(E[i].v)) {
            int fu=fin(E[i].u),fv=fin(E[i].v);
            if(fu==fv) ans+=E[i].w;
            else fa[fu]=fv;
        }
    }
    cout<<ans<<endl;
    return 0;
}
/*
g++ 2.cpp -O2 -std=c++14 -o 2&&2 < in.txt > out.txt
*/
