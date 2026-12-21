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
constexpr int M=1.6e7;
constexpr u32 S=(1<<20)-1;

struct HashTable{
    int tt[S+1],val[S+1],m;
    u64 key[S+1];
    inline int get(const u64 x,int t){
        int p=cp::splitmix64(x)&S;
        while(tt[p]==t&&key[p]!=x)p++,p&=S;
        if(tt[p]!=t)tt[p]=t,key[p]=x,val[p]=m++;
        return val[p];
    }
    inline int get2(const u64 x,int t){
        int p=cp::splitmix64(x)&S;
        while(tt[p]==t&&key[p]!=x)p++,p&=S;
        if(tt[p]!=t)return -1;
        return val[p];
    }
}*h;

bool vis[M];

struct graph{
    int nxt[M*2],to[M*2];
    int q[M],ql,qr,nn;
    bool vis[M];
    int head[M];
    int cnt,m;
    inline void init(int n){
        memset(head,-1,sizeof(int)*n);
        vis[0]=1,cnt=1;
    }
    inline void add(int u,int v){
        if(vis[u]){
            if(!vis[v])vis[v]=1,q[qr++]=v,cnt+=v<nn;
        }
        else{
            nxt[m]=head[u],head[u]=m,to[m++]=v;
        }
    }
    inline bool check(int n){
        while(ql<qr&&cnt<n){
            int u=q[ql++];
            for(int i=head[u];~i;i=nxt[i]){
                const int v=to[i];
                if(!vis[v])vis[v]=1,q[qr++]=v,cnt+=v<nn;
            }
        }
        return cnt==n;
    }
}*G1,*G2;


int pool1[M / 2], *popre = pool1;
int pool2[M / 2], *posuf = pool2;

int main(){
    cp::init_io();
    int n;
    cin>>n;
    h=new HashTable;
    h->m=n;
    vector<string> s(n);
    vector<int*> pre(n),suf(n);
    vector<u64> spre(n),ssuf(n);
    int sum=0,lim=1e9;
    for(int i=0;i<n;i++){
        cin>>s[i];
        sum+=s[i].size(),lim=min<int>(lim,s[i].size());
    }
    sort(s.begin(),s.end(),[&](const string&s,const string&t){return s.size()>t.size();});
    for(int i=0;i<n;i++){
        int w = s[i].size();
        pre[i] = popre, suf[i] = posuf;
        popre += w + 2, posuf += w + 2;
    }
    u64 mult=1;
    for(int x=1;x<=s[0].size();x++){
        for(int i=0;i<n&&x<=(int)s[i].size();i++){
            spre[i]=spre[i]*T+s[i][x-1];
            pre[i][x]=h->get(spre[i],x);
        }
        for(int i=0;i<n&&x<=(int)s[i].size();i++){
            ssuf[i]=ssuf[i]+(u64)s[i].end()[-x]*mult;
            suf[i][x]=h->get2(ssuf[i],x);
            if(~suf[i][x])vis[suf[i][x]]=1;
        }
        mult*=T;
    }
    for(int i=0;i<n;i++)for(int j=0;j<s[i].size();j++)if(!vis[pre[i][j+1]])pre[i][j+1]=-1;
    // for(int i=0;i<n;i++){
    //     const size_t w=s[i].size();
    //     sum+=w,lim=min<int>(lim,w);
    //     pre[i].resize(w+1);
    //     suf[i].resize(w+1);
    //     u64 cur=0,mult=1;
    //     for(int j=0;j<w;j++)cur=cur*T+s[i][j],spre[i][j+1]=cur,pre[i][j+1]=h->get(cur);
    //     cur=0;
    //     for(int j=0;j<w;j++){
    //         cur+=(u64)s[i].end()[-j-1]*mult;
    //         mult*=T;
    //         ssuf[i][j+1]=cur;
    //         // suf[i][j+1]=h->get2(cur);
    //     }
    // }
    // for(int x=m;)
    // for(int i=0;i<n;i++){
    //     const size_t w=s[i].size();
    //     u64 cur=0,mult=1;
    // }
    int m=h->m;
    delete h;
        lim=min(lim,sum/n);
    int ans1=0,ans2=0;
    {
        G1=new graph;
        G1->init(m);
        G1->nn=n;
        auto add=[&](int u,int v){
            if(u==-1||v==-1)return;
            G1->add(u,v);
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
        G2=new graph;
        G2->init(m);
        G2->nn=n;
        auto add=[&](int u,int v){
            if(u==-1||v==-1)return;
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
/*

int pool1[M / 2], *popre = pool1;
int pool2[M / 2], *posuf = pool2;
        pre[i] = popre, suf[i] = posuf;
        popre += w + 2, posuf += w + 2;
*/