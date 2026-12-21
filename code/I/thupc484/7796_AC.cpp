#include <bits/stdc++.h>
using namespace std;
 
#define int long long
#define ld long double

const int inf = 1e18, mod = 998244353;
#define MAXN 1000005
const long double eps = 1e-6;

int sx[30] = {}, sy[30] = {};
int tx[30] = {}, ty[30] = {};

void solve(){
    for(int i = 0; i <= 2; i++)
        cin >> sx[i] >> sy[i];
    for(int i = 0; i <= 2; i++)
        cin >> tx[i] >> ty[i];
    int ix = sx[0], iy = sy[0];
    for(int i = 0; i <= 2; i++){
        sx[i] -= ix, sy[i] -= iy;
        tx[i] -= ix, ty[i] -= iy;
    }
    auto ok = [&](int a1, int b1, int a2, int b2, int c1, int c2) -> bool {
        return ((c1 * b2 - c2 * b1) % (a1 * b2 - a2 * b1) == 0)
            && ((c1 * a2 - c2 * a1) % (b1 * a2 - a1 * b2) == 0);
    };
    auto get_coef = [&](int a1, int b1, int a2, int b2, int c1, int c2){
        return make_pair((c1 * b2 - c2 * b1) / (a1 * b2 - a2 * b1), (c1 * a2 - c2 * a1) / (b1 * a2 - a1 * b2));
    };
    auto work = [&](){
        auto [a1, b1] = get_coef(sx[1], sx[2], sy[1], sy[2], tx[0], ty[0]);
        auto [a2, b2] = get_coef(sx[1], sx[2], sy[1], sy[2], tx[1], ty[1]);
        auto [a3, b3] = get_coef(sx[1], sx[2], sy[1], sy[2], tx[2], ty[2]);
        int a[4] = {0, a1, a2, a3};
        int b[4] = {0, b1, b2, b3};
        auto chk = [&](int i1, int i2, int i3){
            if(a[i2] == a[i1] + 1 && b[i2] == b[i1] && a[i3] == a[i1] && b[i3] == b[i1] + 1)
                return 1;
            if(a[i2] == a[i1] && b[i2] == b[i1] - 1 && a[i3] == a[i1] - 1 && b[i3] == b[i1])
                return 1;
            return 0;
        };
        if(chk(1, 2, 3)){
            if((a1 - b1) % 3 == 0){
                cout << "Yes\n";
                return;
            }
        }
        if(chk(2, 3, 1)){
            if((a2 - b2) % 3 == 1 || (a2 - b2) % 3 == -2){
                cout << "Yes\n";
                return;
            }
        }
        if(chk(3, 1, 2)){
            if((a3 - b3) % 3 == 2 || (a3 - b3) % 3 == -1){
                cout << "Yes\n";
                return;
            }
        }
        cout << "No\n";
    };
    if(ok(sx[1], sx[2], sy[1], sy[2], tx[0], ty[0]) && ok(sx[1], sx[2], sy[1], sy[2], tx[1], ty[1]) && ok(sx[1], sx[2], sy[1], sy[2], tx[2], ty[2])){
        work();
    }
    else cout << "No\n";
}

signed main(){
    ios :: sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}