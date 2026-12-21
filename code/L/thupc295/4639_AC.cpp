/**
 * Author: Milmon
 * Created with milmon-lib (https://github.com/milmonqwq/milmon-lib)
 */

#include <bits/stdc++.h>
#include <cstdint>
#include <utility>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>

// milmon-lib/types.hpp
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = int;
using i64 = long long;
using pii = std::pair<int, int>;
using ll = long long;
using ull = u64;
using ld = long double;
using u128 = __uint128_t;
using i128 = __int128_t;

// milmon-lib/basic.hpp
#define endl '\n'

namespace cp {

inline void init_io(int precision = 10) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr); std::cout.tie(nullptr);
    std::cout << std::fixed << std::setprecision(precision);
    std::cerr << std::fixed << std::setprecision(precision);
}

inline void file_io(const std::string& name) {
    std::freopen((name + ".in").c_str(), "r", stdin);
    std::freopen((name + ".out").c_str(), "w", stdout);
}

}

// milmon-lib ends
using namespace std;
constexpr u32 P=1e9+7;

void solve(){
    int n,k;
    cin>>n>>k;
    vector<vector<int>> G(n);
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v,u--,v--;
        G[u].push_back(v),G[v].push_back(u);
    }
    vector<int> a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    // if(k>0||k%2==1){
    //     cout<<n<<endl;
    // }
    // else{
        int lim;
        // dbg(k%2);
        if(k>0||k&1)lim=n+1;
        else lim=-k/2;
        // dbg(lim);
        // min(d[x], d[y]) - d[z] = -k/2
        u64 ans=n;
        for(int r=0;r<n;r++){
            vector<int> dep(n),g(n),pth;
            auto dfs=[&](auto&&dfs,int u,int from)->void {
                for(int v:G[u])if(v!=from)dep[v]=dep[u]+1,dfs(dfs,v,u);
            };
            dfs(dfs,r,-1);
            vector<int> valid(n);
            for(int i=0;i<n;i++)if(a[i]>a[r]||a[i]==a[r]&&i>r)if(a[i]-a[r]==dep[i]+k)valid[i]=1;
            auto dfs1=[&](auto&&dfs,int u,int from)->void {
                // dbg(u,pth);
                pth.push_back(u);
                if(valid[u]&&lim&&(int)pth.size()>=lim)g[pth.end()[-lim]]++;
                for(int v:G[u])if(v!=from)dep[v]=dep[u]+1,dfs(dfs,v,u);
                pth.pop_back();
            };
            dfs1(dfs1,r,-1);
            vector<u32> dp(n);
            auto dfs2=[&](auto&&dfs,int u,int from)->void { 
                u32 f[2]={1,0},nf[2];
                if(valid[u]){
                    if(lim==0)f[0]++;
                    if(lim==n+1)f[1]++;
                }
                for(int v:G[u])if(v!=from){
                    dfs(dfs,v,u);
                    nf[0]=nf[1]=0;
                    for(int i=0;i<2;i++){
                        nf[i]=(nf[i]+f[i]*(u64)(g[v]+1))%P;
                        
                    }
                    nf[1]=(nf[1]+(u64)f[0]*dp[v])%P;
                    f[0]=nf[0],f[1]=nf[1];
                }
                dp[u]=((u64)f[0]+f[1]+P-1)%P;
            };
            dfs2(dfs2,r,-1);
            ans+=dp[r];
            // dbg(r,dp[r],dp);
        }
        cout<<(ans%P)<<endl;
    // }
}

int main(){
    cp::init_io();
    int T; cin>>T;
    while(T--)solve();
    return 0;
}