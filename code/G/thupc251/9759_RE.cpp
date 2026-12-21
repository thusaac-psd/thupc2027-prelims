#include <bits/stdc++.h>
#define in(x) freopen(#x".in","r",stdin)
#define out(x) freopen(#x".out","w",stdout)
#define ll long long
#define int long long
#define vector basic_string
#define pii array<int,2>
using namespace std;
ll read(){
    ll s=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9') (ch=='-')&&(f=-1),ch=getchar();
    while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
    return s*f;
}
int n,m,vis1[200010],vis2[200010],ans,f[200010];
struct node{int u,v,w;}c[200010];
vector<int>e[200010],d[200010];
queue<int>q;
int find(int u){return u==f[u]?u:f[u]=find(f[u]);}
signed main(){
    //ios::sync_with_stdio(false);
    n=read(),m=read();
    for(int i=1,u,v,w;i<=m;i++){
        u=read(),v=read(),w=read();
        c[i]={u,v,w};
        e[u]+=v,d[v]+=u;
    }
    int s=read(),P=read();
    vector<int>R;
    while(P--) R+=read();
    vis1[s]=1,q.push(s);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:e[u]) if(!vis1[v]) vis1[v]=1,q.push(v);
    }
    for(int v:R) vis2[v]=1,q.push(v);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:d[u]) if(!vis2[v]) vis2[v]=1,q.push(v);
    }
    sort(c+1,c+1+m,[&](node x,node y){return x.w>y.w;});
    for(int i=1;i<=n;i++) f[i]=i;
    for(int v:R) f[find(v)]=find(R[0]);
    for(int i=1;i<=m;i++){
        if(!vis1[c[i].u]||!vis2[c[i].v]) continue;
        ans+=c[i].w;
        if(find(c[i].u)!=find(c[i].v)) ans-=c[i].w;
        f[find(c[i].u)]=find(c[i].v);
    }
    printf("%lld\n",ans);
    return 0;
}