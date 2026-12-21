#include<bits/stdc++.h>
#define int long long
using namespace std;

namespace YJR{
int read(){
    int ret=0,f=1;char c=getchar();
    while(!isdigit(c)){if(c=='-')f=-f;c=getchar();}
    while(isdigit(c)){ret=ret*10+c-'0';c=getchar();}
    return ret*f;
}

int n,m;
vector<pair<int,int>> nxt[300005],rb[300005];
bool tag1[300005],tag2[300005];
int fa[300005];
struct Node{
    int x,y,w;
    bool used;
    bool operator<(const Node b)const{return w>b.w;}
}ed[300005];
int getfa(int x){
    if(fa[x]==x) return x;
    return fa[x]=getfa(fa[x]);
}
void dfs1(int x){
    tag1[x]=1;
    for(auto [it,_]:nxt[x]){
        if(tag1[it]) continue;
        dfs1(it);
    }
}
void dfs2(int x){
    if(tag2[x]) return ;
    tag2[x]=1;
    for(auto [it,_]:rb[x]){
        if(tag2[it]) continue;
        dfs2(it);
    }
}
signed main(){
    n=read(),m=read();
    for(int i=1;i<=m;i++){
        int x=read(),y=read(),w=read();
        nxt[x].push_back({y,w});
        rb[y].push_back({x,w});
        ed[i]={x,y,w};
    }
    int st=read(),q=read();
    dfs1(st);
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1,x;i<=q;i++){
        dfs2(x=read());
        fa[x]=0;
    }
        
    sort(ed+1,ed+1+m);
        int ans=0;
    for(int i=1;i<=n;i++){
        int l=ed[i].x,r=ed[i].y;
        if(!(tag1[l]&&tag2[l])||!(tag1[r]&&tag2[r])) continue;
        ans+=ed[i].w;
        if(getfa(l)==getfa(r)) continue;
        fa[getfa(r)]=getfa(l);
        ans-=ed[i].w;
    }
    cout<<ans;
    return 0;
}

}
signed main(){return YJR::main();}
