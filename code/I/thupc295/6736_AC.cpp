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
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define endl '\n'
#define pb push_back
#define pf push_front
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fi first
#define se second
#define vei vector<int>
#define pq priority_queue
#define lb lower_bound
#define ub upper_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
int x[4],y[4],a[4],b[4],u[4],v[4],f[4],g[4];
bool check(){
    for(int i=1;i<=3;i++) f[i]=a[i]-u[i],g[i]=b[i]-v[i];
    if(f[1]!=f[2]||f[2]!=f[3]||g[1]!=g[2]||g[2]!=g[3]) return 0;
    int p1=a[1],q1=b[1],p2=a[2]+a[3]-a[1],q2=b[2]+b[3]-b[1],p3=a[3]+a[3]-a[2],q3=b[3]+b[3]-b[2];
    int xx=u[1]-p1,yy=v[1]-q1;
    i128 fx=p2-p1,fy=q2-q1,gx=p3-p1,gy=q3-q1;
    i128 kk=fx*gy-fy*gx;
    if((xx*gy-yy*gx)%kk)return 0;
    if((fx*yy-fy*xx)%kk)return 0;
    return 1;
}
void solve(){
    for(int i=1;i<=3;i++) cin>>x[i]>>y[i];
    for(int i=1;i<=3;i++) cin>>u[i]>>v[i];
    
    for(int i=1;i<=3;i++) a[i]=x[i],b[i]=y[i];
    if(check()) return cout<<"YES"<<endl,void();
    
    a[1]=(a[2]+a[3]-a[1]),b[1]=(b[2]+b[3]-b[1]);
    if(check()) return cout<<"YES"<<endl,void();
    
    a[2]=(a[1]+a[3]-a[2]),b[2]=(b[1]+b[3]-b[2]);
    if(check()) return cout<<"YES"<<endl,void();
    
    a[1]=(a[2]+a[3]-a[1]),b[1]=(b[2]+b[3]-b[1]);
    if(check()) return cout<<"YES"<<endl,void();
    
    for(int i=1;i<=3;i++) a[i]=x[i],b[i]=y[i];
    a[2]=(a[1]+a[3]-a[2]),b[2]=(b[1]+b[3]-b[2]);
    if(check()) return cout<<"YES"<<endl,void();
    
    a[1]=(a[2]+a[3]-a[1]),b[1]=(b[2]+b[3]-b[1]);
    if(check()) return cout<<"YES"<<endl,void();
    
    cout<<"NO"<<endl;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    signed T=1;
    cin>>T;
    while(T--) solve();
    return 0;
}