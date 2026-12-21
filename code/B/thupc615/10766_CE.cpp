#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,avx2,popcnt,tune=native")
#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;
const int N=1.5e7+1.5+5+5;
typedef unsigned int uint64;
const uint64 base=131;
struct graph{
    struct Edge{
        int v,nxt;
    }G[N*2];
    int tot,scc[N],h[N],dfn[N],low[N],cnt,st[N],sz,res;
    bool inst[N];
    void Add(int u,int v){
        G[++tot]=Edge{v,h[u]};
        h[u]=tot;
    }
    void init(int n){
        for(int i=1;i<=n;i++)
            h[i]=scc[i]=dfn[i]=low[i]=0;
        tot=cnt=sz=res=0;
    }
    void tarjan(int u){
        dfn[u]=low[u]=++cnt;
        st[++sz]=u,inst[u]=1;
        for(int i=h[u];i;i=G[i].nxt){
            if(!dfn[G[i].v]){
                tarjan(G[i].v);
                low[u]=min(low[u],low[G[i].v]);
            }else if(inst[G[i].v]) low[u]=min(low[u],dfn[G[i].v]);
        }
        if(low[u]==dfn[u]){
            res++;
            while(true){
                int t=st[sz];
                sz--,inst[t]=0;
                scc[t]=res;
                if(t==u) break;
            }
        }
    }
}g;
gp_hash_table<uint64,int>hid;
int id,n,mn=1e9;
string s[150005];
int findid(uint64 a){
    if(hid.find(a)!=hid.end()) return hid[a];
    else return hid[a]=++id;
}
bool check(int x){
    for(int i=1;i<=n;i++){
        uint64 h=0,p=1;
        for(int j=0;j<s[i].size();j++){
            h=h*base+s[i][j];
            if(j+1>=x) g.Add(findid(h),i);
        }
        h=0;
        for(int j=1;j<=s[i].size();j++){
            h=s[i][s[i].size()-j]*p+h;
            p*=base;
            if(j>=x) g.Add(i,findid(h));
        }
    }
    for(int i=1;i<=id;i++)
        if(!g.dfn[i]) g.tarjan(i);
    for(int i=1;i<=n;i++)
        if(g.scc[i]!=g.scc[1]){
            g.init(id);
            return false;
        }
    g.init(id);
    return true;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i],mn=min(mn,(int)s[i].size());
    if(n==1){
        cout<<s[1].size();
        return 0;
    }
    id=n;
    int l=0,r=mn;
    while(r-l>2){
        int mid=(l+r)>>1;
        if(check(mid)) l=mid;
        else r=mid;
    }
    for(int i=r;i>=l;i--)
        if(check(i)){
            cout<<i;
            return 0;
        }
    cout<<0;
    return 0;
}
