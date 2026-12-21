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
constexpr u64 T=1145141;

int main(){
    cp::init_io();
    int n;
    cin>>n;
    vector<string> s(n);
    vector<vector<u64>> pre(n),suf(n);
    unordered_map<u64,int> mp;
    int m=n,sum=0,lim=1e9;
    for(int i=0;i<n;i++){
        cin>>s[i];
        const size_t w=s[i].size();
        sum+=w,lim=min<int>(lim,w);
        pre[i].resize(w+1);
        suf[i].resize(w+1);
        for(int j=0;j<w;j++)pre[i][j+1]=pre[i][j]*T+s[i][j];
        u64 mult=1;
        for(int j=0;j<w;j++){
            suf[i][j+1]=suf[i][j]+(u64)s[i].end()[-j-1]*mult;
            mult*=T;
        }
        for(u64 x:pre[i])if(!mp.count(x))mp[x]=m++;
        for(u64 x:suf[i])if(!mp.count(x))mp[x]=m++;
    }
    lim=min(lim,sum/n);
    struct graph{
        vector<vector<int>> G;
        queue<int> Q;
        vector<int> vis;
        int cnt;
        graph(int n){
            G.resize(n),vis.resize(n),vis[0]=1,cnt=1;
        }
        inline void add(int u,int v){
            if(vis[u]){
                if(!vis[v])vis[v]=1,Q.push(v);
            }
            else{
                G[u].push_back(v);
            }
        }
        inline bool check(int n){
            while(!Q.empty()){
                int u=Q.front();
                if(u<n)cnt++;
                Q.pop();
                for(int v:G[u])if(!vis[v])vis[v]=1,Q.push(v);
            }
            return cnt==n;
        }
    }G1(m),G2(m);
    auto add=[&](int u,int v){
        G1.add(u,v),G2.add(v,u);
    };
    for(int i=0;i<n;i++){
        for(int p=lim+1;p<=(int)s[i].size();p++){
            add(i,mp[pre[i][p]]);
            add(mp[suf[i][p]],i);
        }
    }
    for(int x=lim;x;x--){
        for(int i=0;i<n;i++){
            add(i,mp[pre[i][x]]);
            add(mp[suf[i][x]],i);
        }
        if(G1.check(n)&&G2.check(n)){
            cout<<x<<endl;
            return 0;
        }
    }
    cout<<0<<endl;
    return 0;
}