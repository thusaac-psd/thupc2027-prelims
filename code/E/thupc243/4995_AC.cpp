#include <bits/stdc++.h>
using namespace std;

template <typename T> inline bool ckmx(T &x, T y){return (x < y) ? (x = y, 1) : 0;}
template <typename T> inline bool ckmn(T &x, T y){return (x > y) ? (x = y, 1) : 0;}
typedef long long ll;

const int N = 1e5 + 5;

int n;
bool res[N];

void solve(){
    cin >> n;
    int x = (n + 1) / 2;
    cout << x << endl;
    for(int i = 1; i <= x; i++)
        cout << i << ' ' << min(n, i + x - 1) << endl;
    for(int i = 1; i <= x; i++){
        char c;
        cin >> c;
        res[i] = c - '0';
    }
    if(res[1]){
        int cnt = 0;
        for(int i = 1; i <= x; i++)
            cnt += res[i];
        cout << cnt << endl;
    }else{
        int cnt = 0;
        for(int i = 1; i <= x; i++)
            cnt += !res[i];
        cout << cnt + x << endl;
    }
}

int main(){
    cin.tie(nullptr) -> sync_with_stdio(0);
    int T = 1;
    // cin >> T;
    while(T--){
        solve();
    }
    return 0;
}