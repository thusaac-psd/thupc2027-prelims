#include <bits/stdc++.h>
using namespace std;
#define int long long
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

int dp[N],pw[N],anss;

void dfs2(int u,int f,int len){
    if(len>=1) anss+=pw[len-1];
    anss%=M;
    ++len;
    int fl=0;
    for(auto v:g[u]){
        if(a[v]==a[u]+1&&v!=f){
            dfs2(v,u,len);
            fl=1;
        }
    }

}

void solve111(){
    anss=0;
    for(int i=1;i<=n;++i){
        dfs2(i,0,0);
    }
    anss+=n;
    anss%=M;
    cout<<anss<<'\n';
}

void solve(){
    cin>>n>>k;
    pw[0]=1;
    for(int i=1;i<=n;++i){
        g[i].clear();
        pw[i]=pw[i-1]*2%M;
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
    if(k==0){
        solve111();
        return;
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