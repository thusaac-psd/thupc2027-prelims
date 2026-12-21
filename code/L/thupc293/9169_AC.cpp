#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
using u32=uint32_t;
using u64=uint64_t;
constexpr u32 P=1000000007;
using ll=long long;
ll k;
u32 pw[2001],iv[2001];
ll a[2001];
vector<int>edge[2001];
int dis[2001];
void dfs(int u){
    for(const auto&v:edge[u])
        if(dis[v]<0)
            dis[v]=dis[u]+1,dfs(v);
}
int S;
u32 dfs0(int u,int c){
    u64 cnt=0;
    if(a[S]-a[u]==dis[u])cnt+=pw[c],++c;
    for(const auto&v:edge[u])if(dis[v]<0)dis[v]=dis[u]+1,cnt+=dfs0(v,c);
    return cnt%P;
}
vector<int>qwq[2001];
int stk[2001],tp;
int id[2001];
void dfs1(int u){
    stk[tp++]=u;
    if((a[S]>a[u]||(S<u&&a[S]==a[u]))&&a[S]-a[u]==dis[u]+k)++qwq[stk[dis[u]+k/2]][id[dis[u]+k/2]];
    for(int i=0;i<(int)edge[u].size();++i)
        if(dis[edge[u][i]]<0)
            dis[edge[u][i]]=dis[u]+1,id[tp-1]=i,dfs1(edge[u][i]);
    --tp;
}
u32 dfs2(int u,u32 cur){
    u32 cnt=1;
    for(const auto&x:qwq[u])cnt=u64(x+1)*cnt%P;
    u64 s=u64(cnt-1)*cur%P;
    cur+=s;
    for(int i=0;i<(int)edge[u].size();++i)
        if(dis[edge[u][i]]==dis[u]+1)
            s+=dfs2(edge[u][i],u64(cur)*iv[qwq[u][i]+1]%P);
    return s%P;
}
void work(){
    int n;
    cin>>n>>k;
    pw[0]=1;
    for(int i=1;i<=n;++i)pw[i]=pw[i-1]<<1,pw[i]=min(pw[i],pw[i]-P);
    iv[1]=1;
    for(int i=2;i<=n;++i)iv[i]=u64(P-P/i)*iv[P%i]%P;
    for(int i=1;i<=n;++i)edge[i].clear();
    for(int _=n,u,v;--_;){
        cin>>u>>v;
        edge[u].push_back(v),edge[v].push_back(u);
    }
    for(int i=1;i<=n;++i)cin>>a[i];
    u64 res=n;
    if(k>0||(k&1)){
        for(int i=1;i<=n;++i){
            fill(dis+1,dis+n+1,-1);
            dis[i]=0,dfs(i);
            for(int j=1;j<i;++j)
                if(abs(a[i]-a[j])==dis[j]+k)
                    ++res;
        }cout<<res<<'\n';
        return;
    }
    if(!k){
        for(S=1;S<=n;++S){
            fill(dis+1,dis+n+1,-1);
            dis[S]=0;
            for(const auto&u:edge[S])dis[u]=1,res+=dfs0(u,0);
        }cout<<res%P<<'\n';
        return;
    }
    for(S=1;S<=n;++S){
        for(int i=1;i<=n;++i)qwq[i]=vector<int>(edge[i].size()),dis[i]=-1;
        dis[S]=0;
        dfs1(S);
        res+=dfs2(S,1);
    }cout<<res%P<<'\n';
}
void main(){
    int t;
    for(cin>>t;t--;work());
}
}
int main(){
    ios_base::sync_with_stdio(false),cin.tie(nullptr);
    Mortis::main();
    return 0;
}