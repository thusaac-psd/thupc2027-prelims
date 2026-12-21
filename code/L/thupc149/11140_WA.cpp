#include <bits/stdc++.h>
using namespace std;
#define N 2007
#define M 1000000007
bitset<N> bst[N];
int LCA[N][N];
int dep[N];
int n,k;
vector<int> g[N];
int T;

int a[N];

int dis(int u,int v){
    return dep[u]+dep[v]-2*(dep[LCA[u][v]]);
}

vector<int> dfs1(int u,int f){
    dep[u]=dep[f]+1;
    vector<int> ans;
    ans.push_back(u);
    for(auto v:g[u]){
        if(v!=f){
            auto kk=dfs1(v,u);
            for(auto cc:kk){
                int ll=ans.size();
                for(int i=0;i<ll;++i){
                    int aa=ans[i],bb=cc;
                    LCA[aa][bb]=LCA[bb][aa]=u;
                }
            }
            for(auto cc:kk){
                ans.push_back(cc);
            }
        }
    }
    for(auto v:ans){
        LCA[v][u]=LCA[u][v]=u;
    }
    return ans;
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;++i){
        g[i].clear();
    }
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) LCA[i][j]=0;
    for(int i=1;i<=n;++i){
        dep[i]=0;
        bst[i].reset();
        cin>>a[i];
    }
    dfs1(1,0);
    // for(int i=1;i<=n;++i){
    //     for(int j=1;j<=n;++j){
    //         cout<<dis(i,j)<<' ';
    //     }
    //     cout<<'\n';
    // }
    int ans=0,rr2=0;
    for(int i=1;i<=n;++i){
        ++ans;//1
        for(int j=1;j<=n;++j){
            if(i!=j&&abs(a[i]-a[j])==dis(i,j)+k){
                ++rr2;
                bst[i].set(j);
            }
        }
    }
    rr2/=2;
    ans+=rr2;
    // cout<<ans<<'\n';
    int rr=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            if(i!=j&&abs(a[i]-a[j])==dis(i,j)+k){
                // cout<<(bst[i]&bst[j]).count()<<'\n';
                rr+=(bst[i]&bst[j]).count();
            }
        }
    }
    rr/=6;
    ans+=rr;
    ans%=M;
    cout<<ans<<'\n';
}

signed main(){
    // freopen("L.out","w",stdout);
    cin>>T;
    while(T--){
        solve();
    }
}