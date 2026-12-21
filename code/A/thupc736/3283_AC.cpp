#include <bits/stdc++.h>
#define int long long
#define sor(i, l, r) for (int i = (l); i <= (r); ++i)
#define sir(i, l, r) for (int i = (l); i < (r); ++i)
#define ros(i, r, l) for (int i = (r); i >= (l); --i)
using namespace std;
namespace Eaux {
    constexpr const int P = 998244353;
    int T;
    void work() {
        cin>>T;
        while(T--){
            string s,t;
            cin>>s>>t;
            unordered_map<char,int> mp,pm;
            for(char c:s){
                mp[c]^=1;
            } 
            for(char c:t){
                pm[c]^=1;
            } 
            bool f=1;
            sor(i,'a','z'){
                if(mp[i]^pm[i]) f=0;
            }
            cout<<f;
        }
    }
}
void file(const string &s) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}
signed main() {
    // file("test");
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    return Eaux::work(), 0;
}
