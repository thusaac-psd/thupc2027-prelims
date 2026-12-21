#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
int n, m, d[MAXN];

void solve(){
    cin >> n;
    for(int i = 1; i <= n; ++i) d[i] = 0;
    int x = (n + 1) / 2;
    cout << x << endl;
    for(int i = 1; i <= x; ++i){
        cout << i << ' ' << min(n, i + x - 1) << endl;
    }
    for(int i = 1; i <= x; ++i){
        char c; cin >> c;
        if(c == '0'){
            d[i]++, d[min(n, i + x - 1) + 1]--;
        }else{
            d[1]++, d[i]--;
            d[min(n, i + x - 1) + 1]++, d[n + 1]--;
        }
    }
    for(int i = 1; i <= n; ++i){
        if((d[i] += d[i - 1]) == 0){
            cout << i << endl;
            return;
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T = 1; while(T--) solve();

    return 0;
}