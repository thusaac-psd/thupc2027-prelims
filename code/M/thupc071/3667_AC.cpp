#include <bits/stdc++.h>
#define int long long
#define gc getchar
#define rep(i, a, b) for(int i=a; i<=b; i++)
const int N = 1e6 + 10;

using namespace std;

int rd(){
    char c = gc(); int re = 0;
    while(c < '0' || c > '9') c = gc();
    while(c >= '0' && c <= '9') re = re*10+c-'0', c = gc();
    return re;
}

signed main(){
    // freopen("x.in", "r", stdin);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cout << "Mirror";
}