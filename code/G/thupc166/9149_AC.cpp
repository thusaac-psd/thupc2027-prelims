#include<bits/stdc++.h>
const int N=6e5;
const int inf=1e9;
int n,m;
int first[N+5],to[N+5],nxt[N+5],num,w[N+5],S,ss;
void add(int x,int y,int s){to[++num]=y,nxt[num]=first[x],first[x]=num,w[num]=s;}
int f[N+5],g[N+5];
std::vector<int>e[N+5];
int q[N+5],head,tail;
struct node{
    int x,y,s;
}ed[N+5];
int cnt;
bool operator<(node A,node B){return A.s>B.s;}
int fa[N+5];
long long ans;
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1,x,y,s;i<=m;++i){
        scanf("%d%d%d",&x,&y,&s);
        add(x,y,s);
    }
    scanf("%d%d",&S,&ss);
    for(int i=1,x;i<=ss;++i){
        scanf("%d",&x);
        add(x,n+1,inf);
    }
    ++n;
    for(int i=1;i<=n;++i)for(int j=first[i];j;j=nxt[j])e[to[j]].push_back(i);
    head=tail=0;
    f[S]=1,q[tail++]=S;
    while(head!=tail){
        for(int i=first[q[head]];i;i=nxt[i])if(!f[to[i]]){
            f[to[i]]=1;
            q[tail++]=to[i];
        }
        ++head;
    }
    head=tail=0;
    g[n]=1,q[tail++]=n;
    while(head!=tail){
        //printf("%d\n",q[head]);
        for(int i:e[q[head]])if(!g[i]){
            g[i]=1;
            q[tail++]=i;
        }
        ++head;
    }
    for(int i=1;i<=n;++i)if(f[i]&&g[i]){
        for(int j=first[i];j;j=nxt[j])if(f[to[j]]&&g[to[j]]){
            ed[++cnt]=(node){i,to[j],w[j]};
            ans+=w[j];
        }
    }
    std::sort(ed+1,ed+cnt+1);
    for(int i=1;i<=n;++i)fa[i]=i;
    for(int i=1;i<=cnt;++i){
        ed[i].x=find(ed[i].x);
        ed[i].y=find(ed[i].y);
        if(ed[i].x!=ed[i].y)ans-=ed[i].s,fa[ed[i].x]=ed[i].y;
    }
    printf("%lld\n",ans);
    return 0;
}