#include<bits/stdc++.h>
using namespace std;
using ll=long long;
struct edge{
    int u,v,w;
};
edge e[300005],ae[300005];
int hd1[300005],to1[300005],nx1[300005],ec1;
int hd2[300005],to2[300005],nx2[300005],ec2;
int que[300005],fa[300005];
bool vis1[300005],vis2[300005],isq[300005];
void add1(int u,int v){
    to1[++ec1]=v;nx1[ec1]=hd1[u];hd1[u]=ec1;
}
void add2(int u,int v){
    to2[++ec2]=v;nx2[ec2]=hd2[u];hd2[u]=ec2;
}
int getf(int x){
    while(fa[x]!=x) x=fa[x]=fa[fa[x]];
    return x;
}
bool cmp(const edge &a,const edge &b){
    return a.w>b.w;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>e[i].u>>e[i].v>>e[i].w;
        add1(e[i].u,e[i].v);
        add2(e[i].v,e[i].u);
    }
    int s,l;
    cin>>s>>l;
    int lo=0,hi=0;
    for(int i=1;i<=l;i++){
        int q;cin>>q;
        isq[q]=1;
        vis2[q]=1;
        que[hi++]=q;
    }
    while(lo<hi){
        int u=que[lo++];
        for(int i=hd2[u];i;i=nx2[i]){
            int v=to2[i];
            if(!vis2[v]){
                vis2[v]=1;
                que[hi++]=v;
            }
        }
    }
    lo=hi=0;
    vis1[s]=1;
    que[hi++]=s;
    while(lo<hi){
        int u=que[lo++];
        for(int i=hd1[u];i;i=nx1[i]){
            int v=to1[i];
            if(!vis1[v]){
                vis1[v]=1;
                que[hi++]=v;
            }
        }
    }
    int cnt=0;
    ll ans=0;
    for(int i=1;i<=m;i++){
        if(vis1[e[i].u]&&vis2[e[i].v]){
            ae[++cnt]=e[i];
            ans+=e[i].w;
        }
    }
    sort(ae+1,ae+cnt+1,cmp);
    for(int i=0;i<=n;i++) fa[i]=i;
    for(int i=1;i<=cnt;i++){
        int u=isq[ae[i].u]?0:ae[i].u;
        int v=isq[ae[i].v]?0:ae[i].v;
        u=getf(u);v=getf(v);
        if(u!=v){
            fa[u]=v;
            ans-=ae[i].w;
        }
    }
    cout<<ans<<endl;
    return 0;
}