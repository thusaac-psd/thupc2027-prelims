#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
long long n,m;
vector<int>ljb[300005],ljb1[300005];
struct ab{
    int u,v;
    long long w;
};
vector<ab>e;
inline void add(int u,int v){
    ljb[u].pb(v);
    ljb1[v].pb(u);
}
int s,l;
bool vis[300005],vis1[300005],b[300005];
void f(int wz){
    if(vis[wz])return;
    vis[wz]=1;
    for(int i=0;i<ljb[wz].size();i++){
        int t=ljb[wz][i];
        f(t);
    }
}
void f1(int wz){
    if(vis1[wz])return;
    vis1[wz]=1;
    for(int i=0;i<ljb1[wz].size();i++){
        int t=ljb1[wz][i];
        f1(t);
    }
}
int pa[300005];
int find(int wz){
    if(pa[wz]==wz)return wz;
    return pa[wz]=find(pa[wz]);
}
inline bool lk(int u,int v){
    u=find(u),v=find(v);
    if(u==v){
        return 0;
    }
    pa[u]=v;
    return 1;
}
bool cmp(ab x,ab y){
    return x.w>y.w;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    long long ans=0;
    for(int i=1;i<=m;i++){
        ab t;
        cin>>t.u>>t.v>>t.w;
        add(t.u,t.v);
        e.pb(t);
    }
    cin>>s>>l;
    for(int i=1;i<=l;i++){
        int t;
        cin>>t;
        add(t,n+1);
        ab t1;
        t1.u=t;
        t1.v=n+1;
        t1.w=1ll<<40;
        e.pb(t1);
    }
    f(s);
    f1(n+1);
    for(int i=1;i<=n+1;i++){
        b[i]=vis[i]&&vis1[i];
        pa[i]=i;
    }
    sort(e.begin(),e.end(),cmp);
    for(int i=0;i<e.size();i++){
        int u=e[i].u,v=e[i].v;
        if(b[u]&&b[v]){
            if(!lk(u,v)){
                ans+=e[i].w;
            }
        }
    }
    cout<<ans;
    return 0;
}
