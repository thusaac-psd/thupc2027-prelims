#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using vec = vector<ll>;
using arr = array<ll, 2>;
const int mod = 1000000000 + 7;
const int N = 500000 + 7;
const ll inf = (1LL << 62) - 1;

#ifdef LOCAL
struct CerrColor {
    CerrColor()  { std::cerr << "\033[91m"; }
    ~CerrColor() { std::cerr << "\033[0m"; }
};
#define cerr (CerrColor{}, std::cerr)
#else
#define cerr if constexpr (true) {} else std::cerr
#endif

void solve(){
    string a, b;
    cin >> a >> b;
    for(char c = 'a'; c <= 'z'; ++ c){
        if(count(a.begin(), a.end(), c) % 2 != count(b.begin(), b.end(), c) % 2)
        {
            cout << 0;
            return;
        }
    }
    cout << 1;
}

int main(){

#ifdef LOCAL
    auto f = freopen("input.txt", "r", stdin);
#else
    cin.tie(0);
    ios::sync_with_stdio(false);
#endif
    int T;
    cin >> T;
    while(T --){
        solve();
    }
    return 0;

}