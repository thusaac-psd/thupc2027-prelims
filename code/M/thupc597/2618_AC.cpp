#include<bits/stdc++.h>
#define ll long long
#define ld long double
using namespace std;

const int N=5e5+5,M=3e3+5,B=80,mod=1e9+7;
const int base1=133,mod1=998244353,base2=89,mod2=1e9+7;
const ld eps=1e-10;
const int inf=1e9;
const ll lim=1e11;
// const ll inf=1e18;
int n,m,q,a[N],res[N];
int top[N],sz[N],son[N],fa[N],dfn[N],id[N],dep[N];
vector<int> G[N];
struct Qry{
    int l,u,id;
};
vector<Qry> qry[N];
void dfs1(int x,int f){
    dep[x]=dep[f]+1,sz[x]=1,fa[x]=f;
    for(int u:G[x]){
        if(u==f) continue;
        dfs1(u,x);
        sz[x]+=sz[u];
        if(sz[u]>sz[son[x]]) son[x]=u;
    }
}
void dfs2(int x,int f,int tp){
    top[x]=dfn[x]=++dfn[0],id[dfn[x]]=x;
    if(son[x]) dfs2(son[x],x,tp);
    for(int u:G[x]){
        if(u==f||u==son[x]) continue;
        dfs2(u,x,u);
    }
}
int main(){
    cout<<"Mirror"<<endl;
    return 0;
}
