#include <bits/stdc++.h>
using namespace std;
#define int long long
namespace syk{
    const int maxn = 2e6+5;
    typedef long long ll;
    typedef priority_queue<int> hp;
    hp q[maxn];ll dlt[maxn];
    int T,n,a[maxn],pos[maxn],neg[maxn];
    inline int re(){
        char c;int w=1;
        while((c=getchar())>'9'||c<'0')if(c=='-')w=-1;
        int r=c-'0';
        while((c=getchar())>='0'&&c<='9')r=r*10+c-'0';
        return r*w;
    }
    vector<int> G[maxn];
    void clr(){
        for(int i=1;i<=n;++i)G[i].clear();
    }
    pair<ll,int> get2(int u){
        if(q[u].size() < 1)return make_pair(dlt[u],0);
        else if(q[u].size() < 2)return make_pair(dlt[u]+q[u].top(),0);
        else{
            int tmp = q[u].top();q[u].pop();
            auto ret = make_pair(dlt[u]+(tmp-q[u].top()),q[u].top());
            q[u].push(tmp);
            return ret;
        }
    }
    pair<ll,int> get1(int u){
        if(q[u].size() < 1)return make_pair(dlt[u],0);
        return make_pair(dlt[u],q[u].top());
    }
    void DP(int u,int F){
        dlt[u] = 0;
        while(!q[u].empty())q[u].pop();
        for(int v:G[u])if(v != F){
            DP(v,u);
            // auto [Dlt,tv] = (pos[v]>=pos[u]&&neg[v]>=neg[u])?get2(v):get1(v);
            auto [Dlt,tv] = get2(v);
            dlt[u] += Dlt;
            if(tv+pos[v]-pos[u]>0) q[u].push(tv+pos[v]-pos[u]);
            if(tv+neg[v]-neg[u]>0) q[u].push(tv+neg[v]-neg[u]);
            // printf("%d %d %d %d %d %d %d %d\n",u,v,Dlt,tv,pos[v],pos[u],neg[v],neg[u]);
        }
        // printf("Qu:%d %lld\n",u,dlt[u]);
        // hp t = q[u];
        // while(!t.empty())printf("%d ",t.top()),t.pop();
        // puts("");
    }
    int main(){
        T = re();
        while(T--){
            n = re();
            for(int i=1;i<=n;++i)a[i] = re();
            for(int i=1;i<=n;++i)pos[i] = max(0ll,a[i]),neg[i] = max(0ll,-a[i]);
            for(int i=1,x,y;i<n;++i)x = re(),y = re(),G[x].push_back(y),G[y].push_back(x);
            DP(1,0);
            auto [ans,t] = get2(1);
            // printf("SADS:%d %d %d %d\n",ans,t,pos[1],neg[1]);
            printf("%lld\n",ans+t*2+pos[1]+neg[1]);
            clr();
        }
        return 0;
    }
};
signed main(){return syk::main();}
/*
1
4
1 -1 1 -1
1 2 2 3 3 4
*/