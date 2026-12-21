#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include<set>
#include<cstdlib>
#include<map>
#include<bitset>
#include<random>
#include<ctime>
#include<stdint.h>
#include<queue>
#include<cassert>
#include<climits>
#include<memory>
using namespace std;
const int maxn=300005;
int n,m,g1[maxn],g2[maxn],in[maxn],tp[maxn];
pair<int,pair<int,int>> eg[maxn];
vector<int> tree[maxn],ntr[maxn];
int vis[maxn],idx[maxn],cnt,top[maxn],stk[maxn],stp,tag[maxn],scc[maxn],num;
void tarjan(int s){
    vis[s]=1;
    idx[s]=++cnt;
    top[s]=idx[s];
    stk[++stp]=s;
    tag[s]=1;
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(vis[s_]){
            if(tag[s_])top[s]=min(top[s],idx[s_]);
            continue;
        }
        tarjan(s_);
        top[s]=min(top[s],top[s_]);
    }
    if(top[s]==idx[s]){
        ++num;
        while(1){
            tag[stk[stp]]=0;
            scc[stk[stp]]=num;
            stp--;
            if(stk[stp+1]==s)break;
        }
    }
}
struct bcj{
    int fa[maxn],siz[maxn];
    void clear(){
        for(int i=1;i<=n;++i)fa[i]=i,siz[i]=1;
    }
    int getf(int x){
        if(fa[x]==x)return x;
        return fa[x]=getf(fa[x]);
    }
    bool Merge(int x,int y){
        x=getf(x);y=getf(y);
        if(x==y)return false;
        if(siz[x]>siz[y])swap(x,y);
        fa[x]=y;siz[y]+=siz[x];siz[x]=0;
        return true;
    }
}t1;
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;++i){
        int u,v,w;cin>>u>>v>>w;
        //u=n-u+1;v=n-v+1;
        tree[u].push_back(v);
        eg[i]=make_pair(w,make_pair(u,v));
    }
    for(int i=1;i<=n;++i)if(!vis[i])tarjan(i);
    //for(int i=1;i<=n;++i)printf("%d %d\n",i,scc[i]);
    for(int i=1;i<=n;++i)for(int j=0;j<tree[i].size();++j){
        int i_=tree[i][j];
        if(scc[i]!=scc[i_]){
            ntr[scc[i]].push_back(scc[i_]);
            in[scc[i_]]++;
        }
    }
    queue<int> q;
    for(int i=1;i<=num;++i)if(!in[i])q.push(i);
    int cnt=0;
    while(q.size()){
        int s=q.front();q.pop();
        tp[++cnt]=s;
        for(int j=0;j<ntr[s].size();++j){
            int s_=ntr[s][j];
            in[s_]--;
            if(!in[s_])q.push(s_);
        }
    }
    int s,l;vector<int> t;
    cin>>s>>l;g1[scc[s]]=1;
    t.resize(l);
    for(int i=0;i<l;++i)cin>>t[i],g2[scc[t[i]]]=1;
    for(int i=1;i<=num;++i)if(g1[tp[i]]){
        for(int j=0;j<ntr[tp[i]].size();++j){
            int i_=ntr[tp[i]][j];
            g1[i_]=1;
        }
    }
    for(int i=num;i>=1;--i){
        for(int j=0;j<ntr[tp[i]].size();++j){
            int i_=ntr[tp[i]][j];
            if(g2[i_])g2[tp[i]]=1;
        }
    }
    //printf("%d %d\n",g1[scc[1]],g2[scc[1]]);
    for(int i=1;i<=num;++i)g1[i]&=g2[i];
    t1.clear();
    for(int i=0,j=0;i<t.size();++i){
        int x=t[i];
        if(g1[scc[x]]){
            if(j)t1.Merge(x,j);
            j=x;
        }
    }
    sort(eg+1,eg+m+1);
    long long ans=0;
    for(int i=m;i>=1;--i){
        int u=eg[i].second.first,v=eg[i].second.second,w=eg[i].first;
        if(g1[scc[u]]&&g1[scc[v]]){
            if(!t1.Merge(u,v))ans+=w;
        }
    }
    cout<<ans;
    return 0;
}
/*
4 5
2 1 1100000000
2 3 1300000000
3 2 1200000000
4 3 1500000000
3 4 1400000000
4 2 2 3

*/