#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=3e5+5;
vector<int>p[N],e[N];
int n,m,s,k,fa[N],mk1[N],mk2[N],res;
struct node{
    int x,y,z;
    friend bool operator<(node a,node b){
        return a.z>b.z;
    }
};
vector<node>q1,q2;
void dfs1(int x){
    if(mk1[x])return;
    mk1[x]=1;
    for(auto c:p[x])dfs1(c);
}
void dfs2(int x){
    if(mk2[x])return;
    mk2[x]=1;
    for(auto c:e[x])dfs2(c);
}
int fd(int x){
    if(x==fa[x])return x;
    return fa[x]=fd(fa[x]);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int x,y,z;
        cin>>x>>y>>z;
        q1.push_back({x,y,z});
        p[x].push_back(y);
        e[y].push_back(x);
    }
    cin>>s>>k;
    dfs1(s);
    vector<int>jl;
    while(k--){
        int x;
        cin>>x;
        jl.push_back(x);
        dfs2(x);
    }
    for(int i=1;i<=n;i++)fa[i]=i;
    for(int i=1;i<jl.size();i++)fa[fd(jl[i])]=fa[fd(jl[0])];
    for(auto [x,y,z]:q1){
        if(mk1[x]&&mk1[y]&&mk2[x]&&mk2[y])q2.push_back({x,y,z});
    }
    sort(q2.begin(),q2.end());
    for(auto [x,y,z]:q2){
        if(fd(x)==fd(y)){
            res+=z;
            continue;
        }
        fa[fd(x)]=fd(y);
    }
    cout<<res;
}