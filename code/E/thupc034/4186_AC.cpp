// Computers Are Fast Nowadays
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 5e5 + 5, M = 1e6 + 5;
const int inf = 1e9, mod = 998244353;
const ll INF = 1e18, RMX = 2324814;
mt19937 rd(time(0));
uniform_int_distribution <int> dist(0, RMX);



signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n; cin >> n;
    if (n % 2 == 0){
        cout << n / 2 << "\n" << flush;
        for (int i = 1; i <= n / 2; i ++ ) cout << i << " " << i + n / 2 - 1 << "\n" << flush;
        string s; cin >> s; s = " " + s;
        if (s[1] == '1'){
            for (int i = 1; i <= n / 2; i ++ ){
                if (s[i] == '0'){
                    cout << i - 1 << "\n" << flush;
                    return 0;
                }
            }
            cout << n / 2 << "\n" << flush;
        }
        else{
            for (int i = 2; i <= n / 2; i ++ ){
                if (s[i] == '1'){
                    cout << i + n / 2 - 1 << "\n" << flush;
                    return 0;
                }
            }
            cout << n << "\n" << flush;
        }
    }
    else{
        cout << (n + 1) / 2 << "\n" << flush;
        for (int i = 1; i <= (n + 1) / 2; i ++ ) cout << i << " " << i + (n + 1) / 2 - 1 << "\n" << flush;
        string s; cin >> s; s = " " + s;
        if (s[1] == '1'){
            for (int i = 1; i <= (n + 1) / 2; i ++ ){
                if (s[i] == '0'){
                    cout << i - 1 << "\n" << flush;
                    return 0;
                }
            }
            cout << (n + 1) / 2 << "\n" << flush;
        }
        else{
            for (int i = 1; i <= (n + 1) / 2; i ++ ){
                if (s[i] == '1'){
                    cout << i + (n + 1) / 2 - 1 << "\n" << flush;
                    break;
                }
            }
        }
    }
}