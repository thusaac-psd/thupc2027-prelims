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

void solve() {
    out << "Mirror";
}

#pragma region Tail
signed main() {
    // __FILE_IO__("a");
    std::ios::sync_with_stdio(0),in.tie(0);

    int T = 1;
    // in >> T;
    rep(_t,1,T) solve();

    return 0;  
}
#pragma endregion


/*

.#_.,@.,_.@,`_.`,^.,_.`,_.^__,_.^,_.`,_.,
M_G,Q,W,`_._.`_._,`,`_._,`,``',`.,`_._,`.
D`'R.*#_.`#,`.R,E9K.`O,DWQ.`.8OW_.`B,#@Q`
W_.`,`D,`.Q,_.'5.`',`_W.`',`6._,@,`_8.`'_
Q`'_.*#.*_S_.`*K,._.*'4,._.*K`,'D.*'Q,._.
M_.`,`Q_.`M.*_`S.^,_.`S.^,_.`GME.`.`G._,^

*/