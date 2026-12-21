#include <bits/stdc++.h>
#define int long long
#define double long double
#define pii pair<int,int>
#define sqrt sqrtl
using namespace std;
constexpr int N=200100,M=5010;

void solve(){
    string a,b;
    cin >> a >> b;
    vector<int> cnt(500,0);
    for(char c:a)cnt[c]^=1;
    for(char c:b)cnt[c]^=1;
    for(int i='a';i<='z';i++){
        if(cnt[i]){
            cout << 0;
            return;
        }
    }
    cout << 1;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T=1;
    cin >> T;
    while(T--)solve();
    return 0;
}