#include <bits/stdc++.h>
#define int long long
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define Yes cout << "Yes\n"
#define No cout << "No\n"
#define mpr make_pair
#define pb push_back
#define pob pop_back
#define eb emplace_back
#define all(x) x.begin(),x.end()
#define sz(v) (int)v.size()

using namespace std;
using ll = long long;
using i64 = long long;
using ld = long double;
using pii = pair<int, int>;

template<typename T> inline void chmin(T &a,T b){if (a > b) a = b;}
template<typename T> inline void chmax(T &a,T b){if (a < b) a = b;}

const int inf = 2e9;
const int MOD = 998244353;
const int N = 2e5 + 5;
//mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

inline void FileIO(string s){
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

inline int read(){
    char ch; int s = 0, w = 1;
    while ((ch = getchar()) > '9' || ch < '0') if (ch == '-') w = -1;
    while (ch >= '0' && ch <= '9') s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
    return s * w;
}
char ans[N];
void solve(){
    int n; cin >> n;
    cout << (n + 1) / 2 << endl;
    if (n & 1){
        int m = n / 2;
        for (int i = 1; i <= n - m; i++) cout << i << " " << i + m << endl;
//        cout << endl;
        for (int i = 1; i <= n - m; i++) cin >> ans[i];
        if (ans[1] == '1'){
            int pos = n - m;
            for (int i = 1; i <= n - m; i++){
                if (ans[i] != '1'){
                    pos = i - 1;
                    break;
                }
            }
            cout << pos << endl;
        } else {
            int pos = 1;
            for (int i = n - m; i >= 1; i--){
                if (ans[i] != '1'){
                    pos = i + m + 1;
                    break;
                }
            }
            cout << pos << endl;
        }
    } else {
        int m = n / 2 - 1;
        for (int i = 1; i <= n - m - 1; i++) cout << i << " " << i + m << endl;
//        cout << endl;
        for (int i = 1; i <= n - m - 1; i++) cin >> ans[i];
        if (ans[1] != '1' && ans[n - m - 1] != '1'){
            cout << n << endl;
        } else if (ans[1] == '1'){
            int pos = n - m - 1;
            for (int i = 1; i <= n - m - 1; i++){
                if (ans[i] != '1'){
                    pos = i - 1;
                    break;
                }
            }
            cout << pos << endl;
        } else {
            int pos = 1;
            for (int i = n - m - 1; i >= 1; i--){
                if (ans[i] != '1'){
                    pos = i + m + 1;
                    break;
                }
            }
            cout << pos << endl;
        }
    }
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int32_t T = 1;
    while (T--) solve();

    return 0;
}