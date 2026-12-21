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
    cout << "Mirror" << endl;
}