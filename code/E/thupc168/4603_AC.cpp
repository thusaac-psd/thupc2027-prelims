#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
// #define endl '\n'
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
    int n;
    cin >> n;
    int cnt = (n + 1) / 2;
    int len = (n + 1) / 2;
    cout << cnt << endl;
    for(int i = 1; i <= cnt; i++){
        cout << i << " " << i + len - 1 << endl;
    }
    string str;
    cin >> str;
    if(str[0] == '0'){
        int fi = -1;
        for(int i = 0; i < str.size(); i++){
            if(str[i] == '1'){
                fi = i;
                break;
            }
        }
        if(fi != -1){
            cout << len + fi << endl;
        }else{
            cout << n << endl;
        }
    }else{
        int res = len;
        for(int i = 0; i < str.size(); i++){
            if(str[i] == '0'){
                res = i;
                break;
            }
        }
        cout << res << endl;
    }
}