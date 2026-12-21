#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define endl '\n'
constexpr int N = 1e6 + 10;
constexpr int M = 5e3 + 10;
constexpr int MOD = 998244353;
constexpr int INF = 1e18;
int T;
inline int qpow(int x, int y, int mod){
    int res = 1;
    while(y){
        if(y & 1) res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
inline int inv(int x, int mod){
    return qpow(x, mod - 2, mod);
}
int a[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> T;
    while(T--){
        string s1, s2;
        cin >> s1 >> s2;
        map<char, int> mp1, mp2;
        for(int i = 0; i < s1.size(); i++){
            mp1[s1[i]]++;
        }
        for(int i = 0; i < s2.size(); i++){
            mp2[s2[i]]++;
        }
        int ok = 1;
        for(int i = 0; i < 26; i++){
            char ch = 'a' + i;
            if(mp1[ch] % 2 != mp2[ch] % 2){
                ok = 0;
            }
        }
        cout << ok;
    }
}