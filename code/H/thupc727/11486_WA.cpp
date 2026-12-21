#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e6+50,INF=1e18;
int T,n,val[maxn],ans,l[maxn],r[maxn];
vector<int>m[maxn];
struct Node{
    int type;//0==l,1==r
    int val;
}f[maxn<<2];
int z;
void init(int len){
    ans=0;
    for(int i=1;i<=len;i++) m[i].clear();
}
bool cmp(Node a,Node b){
    return a.val==b.val ? a.type<b.type : a.val<b.val;
}
void dfs(int now,int fa){
    for(int net:m[now]){
        if(net==fa) continue;
        dfs(net,now);
    }
    if(now==1) return;
    int w=0;
    z=0;f[++z]={0,l[now]},f[++z]={1,r[now]},w+=1e9+l[now];
    for(int net:m[now]){
        if(net==fa) continue;
        f[++z]={0,l[net]},f[++z]={1,r[net]},w+=1e9+l[net];
    }
    sort(f+1,f+1+z,cmp);
    int nl=-1e9,nr=-1e9,cntl=0,cntr=z/2;
    int Min=w,ansl=l[now],ansr=r[now];
    for(int i=1;i<=z;i++){
        nl=nr,nr=f[i].val;
        w+=(nr-nl)*(cntl-cntr);
        if(cntl==cntr){
            Min=w,ansl=nl,ansr=nr;
        }
        if(f[i].type==0) cntr--;
        if(f[i].type==1) cntl++;
    }
    ans+=Min,l[now]=ansl,r[now]=ansr;
}
int W[maxn],Wz,cntf;
void solve(){
    cin>>n;init(n);
    for(int i=1;i<=n;i++) cin>>val[i],l[i]=val[i],r[i]=val[i];
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        m[u].push_back(v);
        m[v].push_back(u);
    }
    dfs(1,-1);Wz=cntf=0;
    for(int net:m[1]){
        if(l[net]<0&&r[net]<0) W[++Wz]=r[net],cntf++;
        if(l[net]>0&&r[net]>0) W[++Wz]=l[net];
    }
    sort(W+1,W+1+Wz);
    int Mixz=0,Mixf=0;
    if(cntf) ans-=W[1];
    if(Wz-cntf) ans+=W[Wz];
    if(cntf>=2) val[1]-=W[2],Mixz=W[2]-W[1];
    else if(cntf) Mixz=-W[1];
    if(Wz-cntf>=2) val[1]-=W[Wz-1],Mixf=W[Wz-1]-W[Wz];
    else if(Wz-cntf) Mixf=-W[Wz];
    int Maxval=val[1]+Mixz,Minval=val[1]+Mixf;
    if(Maxval>0&&Minval>0) ans+=Minval;
    if(Maxval<0&&Minval<0) ans-=Maxval;
    cout<<ans<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--) solve();
    return 0;
}
//g++ 20261213.cpp -o 20261213 -O2 -Wall
//./20261213
/*
2
-2 3
1 2
*/