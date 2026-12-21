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
#include <type_traits>
#include <tuple>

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

// milmon-lib/debug.hpp
namespace cp {
namespace detail {

template<typename T, typename = void> struct is_debug_container : std::false_type {};

template<typename T> struct is_debug_container<T, std::void_t<decltype(std::declval<const T&>().begin()), decltype(std::declval<const T&>().end())>> : std::true_type {};

template<typename T, typename = void> struct has_substr : std::false_type {};

template<typename T> struct has_substr<T, std::void_t<decltype(std::declval<const T&>().substr())>> : std::true_type {};

}
}

template<typename T, std::enable_if_t<cp::detail::is_debug_container<T>::value && !cp::detail::has_substr<T>::value, int> = 0>
inline std::ostream& operator<<(std::ostream& os, const T& v);

template<typename T, typename U>
inline std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& v);

template<typename... Ts>
inline std::ostream& operator<<(std::ostream& os, const std::tuple<Ts...>& v);

template<typename T, typename U>
inline std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& v) {
    return os << '(' << v.first << ',' << v.second << ')';
}

template<typename... Ts>
inline std::ostream& operator<<(std::ostream& os, const std::tuple<Ts...>& v) {
    os << '(';
    std::apply([&](const auto&... xs) {
        int f = 0;
        ((os << (f++ ? "," : "") << xs), ...);
    }, v);
    return os << ')';
}

template<typename T, std::enable_if_t<cp::detail::is_debug_container<T>::value && !cp::detail::has_substr<T>::value, int> N>
inline std::ostream& operator<<(std::ostream& os, const T& v) {
    os << '[';
    int f = 0;
    for (const auto& x : v) os << (f++ ? "," : "") << x;
    return os << ']';
}

template<typename... Args> inline void debug_impl(const char* s, const Args&... xs) {
    auto f = [&](const auto& x) {
        while (*s == ' ' || *s == '\t') ++s;
        const char* l = s;
        int dep = 0;
        char quote = 0;
        bool escaped = false;
        while (*s && !(*s == ',' && dep == 0 && quote == 0)) {
            const char c = *s++;
            if (quote) {
                if (escaped) escaped = false;
                else if (c == '\\') escaped = true;
                else if (c == quote) quote = 0;
            } else if (c == '\'' || c == '"') quote = c;
            else if (c == '(' || c == '[' || c == '{') ++dep;
            else if (c == ')' || c == ']' || c == '}') --dep;
        }
        const char* r = s;
        while (r > l && (r[-1] == ' ' || r[-1] == '\t')) --r;
        std::cerr.write(l, r - l) << '=' << x;
        if (*s == ',') { ++s; std::cerr << ", "; }
        else std::cerr << '\n';
    };
    (f(xs), ...);
}

#define debug(...) std::fprintf(stderr, __VA_ARGS__)
#define dbg(...) debug_impl(#__VA_ARGS__, __VA_ARGS__)

// milmon-lib ends
using namespace std;

#define report return cout<<"No"<<endl,void()

void solve(){
    int n;
    cin>>n;
    vector<ll> a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    ll s=accumulate(a.begin(),a.end(),0ll);
    constexpr int B=61;
    array<array<int,B>,B> cnt;
    array<array<vector<int>,B>,B> vec;
    for(int i=0;i<B;i++)cnt[i].fill(0);
    dbg(n);
    for(int i=0;i<n;i++){
        if(s%a[i])report;
        ll x=s/a[i];
        int c2=0,c3=0;
        while(x%2==0)x/=2,c2++;
        while(x%3==0)x/=3,c3++;
        if(x>1)report;
        cnt[c2][c3]++;
        dbg(c2,c3);
        vec[c2][c3].push_back(i);
    }
    vector<vector<int>> ops;
    auto work2=[&](int x,int y){
        assert(x&&cnt[x][y]>=2);
        cnt[x][y]-=2;
        cnt[x-1][y]++;
        ops.emplace_back();
        ops.back().push_back(vec[x][y].back());
        vec[x][y].pop_back();
        ops.back().push_back(vec[x][y].back());
        vec[x][y].pop_back();
        vec[x-1][y].push_back(*min_element(ops.back().begin(),ops.back().end()));
    };
    auto work3=[&](int x,int y){
        assert(y&&cnt[x][y]>=3);
        cnt[x][y]-=3;
        cnt[x][y-1]++;
        ops.emplace_back();
        ops.back().push_back(vec[x][y].back());
        vec[x][y].pop_back();
        ops.back().push_back(vec[x][y].back());
        vec[x][y].pop_back();
        ops.back().push_back(vec[x][y].back());
        vec[x][y].pop_back();
        vec[x][y-1].push_back(*min_element(ops.back().begin(),ops.back().end()));
    };
    for(int x=B-1;~x;x--){
        auto dfs=[&](auto&&dfs,int p,int req)->bool {
            if(p==B)return false;
            if(cnt[x][p]>=req)return true;
            while(cnt[x][p]<req){
                if(!dfs(dfs,p+1,3))return false;
                work3(x,p+1);
            }
            return true;
        };
        if(x==0){
            dfs(dfs,0,1);
        }
        else{
            while(true){
                int y=0;
                while(y<B&&!cnt[x][y])y++;
                if(y==B)break;
                while(cnt[x][y]>=2)work2(x,y);
                if(cnt[x][y]){
                    if(!dfs(dfs,y+1,3))report;
                    work3(x,y+1),work2(x,y);
                }
            }
        }
    }
    cout<<"Yes"<<endl;
    cout<<ops.size()<<endl;
    for(auto v:ops){
        cout<<v.size();
        for(int i:v)cout<<' '<<i+1;
        cout<<endl;
    }
}

int main(){
    cp::init_io();
    int T; cin>>T;
    while(T--)solve();
    return 0;
}

// 0 1 3
// 0 1 3

/*
6 0 0 6 0 0 0 6

*/