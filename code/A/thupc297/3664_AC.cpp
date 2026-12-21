#include <bits/stdc++.h>
using namespace std;
#define int long long
#define x first
#define y second
template<typename T> using v=vector<T>;
using ll= long long;
using LL= long long;
using i128=__int128;
using ull=unsigned long long;
using db=long double;
using ldb=long double;
using pii=pair<int,int> ;
const int N=2e5+10;
const int INF=1e18;
const int mod=998244353;

void solve() {
    string a,b;cin>>a>>b;
    if(((int)a.size()-b.size())&1) return cout<<0,void();
    v<int> cnt(26);
    for(auto t:a) cnt[t-'a']++;
    for(auto t:b) cnt[t-'a']--;
    for(auto x:cnt) {
        if(x&1) return cout<<0,void();
    }
    cout<<1;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
