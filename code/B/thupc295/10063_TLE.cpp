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

#pragma GCC optimize("Ofast","unroll-loops")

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

// milmon-lib/misc/splitmix64.hpp
namespace cp {

inline constexpr u64 splitmix64(u64 x) noexcept {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30U)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27U)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31U);
}

}

// milmon-lib ends
using namespace std;
constexpr u64 T=1145141;
constexpr int M=3.1e7;
constexpr u32 P=4e7+3;

struct HashTable{
    int nxt[M],head[P];
    u64 val[M];
    int m;
    inline int get(const u64 x){
        int p=cp::splitmix64(x)%P;
        for(int i=head[p];i;i=nxt[i])if(val[i]==x)return i;
        nxt[m]=head[p],head[p]=m,val[m++]=x;
        return m-1;
    }
    inline int get2(const u64 x){
        int p=cp::splitmix64(x)%P;
        for(int i=head[p];i;i=nxt[i])if(val[i]==x)return i;
        return -1;
    }
}*h;

struct graph{
    int nxt[M],to[M];
    int q[M],ql,qr;
    vector<int> vis,head;
    int cnt,m;
    inline void init(int n){
        head.resize(n,-1),vis.resize(n),vis[0]=1,cnt=1;
    }
    inline void add(int u,int v){
        if(vis[u]){
            if(!vis[v])vis[v]=1,q[qr++]=v;
        }
        else{
            nxt[m]=head[u],head[u]=m,to[m++]=v;
        }
    }
    inline bool check(int n){
        while(ql<qr){
            int u=q[ql++];
            if(u<n)cnt++;
            for(int i=head[u];~i;i=nxt[i]){
                const int v=to[i];
                if(!vis[v])vis[v]=1,q[qr++]=v;
            }
            // for(int v:G[u])
        }
        return cnt==n;
    }
}*G1,*G2;

int main(){
    cp::init_io();
    int n;
    cin>>n;
    h=new HashTable();
    h->m=n;
    vector<string> s(n);
    vector<vector<int>> pre(n),suf(n);
    int sum=0,lim=1e9;
    for(int i=0;i<n;i++){
        cin>>s[i];
        const size_t w=s[i].size();
        sum+=w,lim=min<int>(lim,w);
        pre[i].resize(w+1);
        suf[i].resize(w+1);
        u64 cur=0,mult=1;
        for(int j=0;j<w;j++)cur=cur*T+s[i][j],pre[i][j+1]=h->get(cur);
        // cur=0;
        // for(int j=0;j<w;j++){
        //     cur+=(u64)s[i].end()[-j-1]*mult;
        //     mult*=T,suf[i][j+1]=h->get(cur);
        // }
    }
    for(int i=0;i<n;i++){
        const size_t w=s[i].size();
        pre[i].resize(w+1);
        suf[i].resize(w+1);
        u64 cur=0,mult=1;
        // for(int j=0;j<w;j++)cur=cur*T+s[i][j],pre[i][j+1]=h->get(cur);
        // cur=0;
        for(int j=0;j<w;j++){
            cur+=(u64)s[i].end()[-j-1]*mult;
            mult*=T,suf[i][j+1]=h->get2(cur);
        }
    }
    int m=h->m;
    delete h;
        lim=min(lim,sum/n);
    int ans1=0,ans2=0;
    {
        G1=new graph();
        G1->init(m);
        auto add=[&](int u,int v){
            if(u==-1)return;
            G1->add(u,v);
            // G2->add(v,u);
        };
        for(int i=0;i<n;i++){
            for(int p=lim+1;p<=(int)s[i].size();p++){
                add(i,pre[i][p]);
                add(suf[i][p],i);
            }
        }
        for(int x=lim;x;x--){
            for(int i=0;i<n;i++){
                add(i,pre[i][x]);
                add(suf[i][x],i);
            }
            if(G1->check(n)){
                ans1=x;
                break;
            }
        }
        delete G1;
    }
    {
        G2=new graph();
        G2->init(m);
        auto add=[&](int u,int v){
            if(u==-1)return;
            G2->add(v,u);
        };
        for(int i=0;i<n;i++){
            for(int p=lim+1;p<=(int)s[i].size();p++){
                add(i,pre[i][p]);
                add(suf[i][p],i);
            }
        }
        for(int x=lim;x;x--){
            for(int i=0;i<n;i++){
                add(i,pre[i][x]);
                add(suf[i][x],i);
            }
            if(G2->check(n)){
                ans2=x;
                break;
            }
        }
        delete G2;
    }
    cout<<min(ans1,ans2)<<endl;
    return 0;
}