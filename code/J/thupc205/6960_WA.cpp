#pragma region Head
#include <bits/stdc++.h>
#ifdef LOCAL
    #include "C:/OI/debug.h"
#else
    #define debug(...) void(0)
    #define dbg(...) void(0)
#endif
#define int long long
typedef long double ld; typedef __int128 i128; typedef unsigned int ull;
typedef std::pair<int,int> pii; typedef std::vector<int> vi;

#define __FILE_IO__(s) freopen(s".in","r",stdin), freopen(s".out","w",stdout)
#define all(x) x.begin(),x.end()
#define All(x) x.begin()+1,x.end()
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, l, r) for (int i = (l); i >= (r); --i)
#define eb emplace_back
#define pb push_back
#define fi first
#define se second

std::ostream &out = std::cout; std::istream &in = std::cin;
template<typename T> void ckmin(T &x,T y) {if(x > y) x = y;}
template<typename T> void ckmax(T &x,T y) {if(x < y) x = y;}
#pragma endregion

int ck(std::string s, vi &ans) {
    int n = s.size();
    std::string a(n,'0');
    ans.clear();

    rep(i,0,n-1) {
        if(a[i] == s[i]) continue;
        if(i + 1 >= n || a[i] != a[i + 1]) return 0;
        ans.eb(i + 2);
        if(i + 2 < n && a[i + 2] == a[i]) a[i + 2] ^= 1;
        a[i] ^= 1;
        a[i + 1] ^= 1;
    }
    return a == s;
}

void solve() {
    int n; std::string s; in >> n >> s;
    vi ans;

    if(!ck(s,ans)) {
        reverse(all(s));
        if(!ck(s,ans)) {
            out << "-1\n";
            return ;
        }
        for(int &x : ans) x = n + 1 - x;
    }
    out << ans.size() << '\n';
    for(int x : ans) out << x << ' ';
    out << '\n';
}

#pragma region Tail
signed main() {
    // __FILE_IO__("a");
    std::ios::sync_with_stdio(0),in.tie(0);

    int T = 1;
    in >> T;
    rep(_t,1,T) solve();

    return 0;  
}
#pragma endregion
