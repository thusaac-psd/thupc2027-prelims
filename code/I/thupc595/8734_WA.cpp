#include <bits/stdc++.h>
using namespace std;
#define forr(i, a, b) for(int i = a; i <= b; ++i)
#define forl(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;

struct Point{
    int x, y;
};

bool pand(int xi, int yi, int xj, int yj, int xk, int yk, int ui, int vi, int uj, int vj, int uk, int vk){
    int xu = xj - xi, yu = yj - yi, xv = xk - xi, yv = yk - yi;
    if (xu != uj - ui || yu != vj - vi || xv != uk - ui || yv != vk - vi){
        // cout << "1";
        return 0;
    }
    int di = (xu * yv - xv * yu);
    if (abs(xu * ui - vi * yu) % abs(di) != 0 || abs(vi * yv - xv * ui) % abs(di) != 0) {
        // cout << "2";
        return 0;
    }
    int a = (xu * ui - vi * yu) / di, b = (vi * yv - xv * ui) / di;
    if (((a % 3 + 3) % 3) == ((b % 3 + 3) % 3)) return 1;
    // cout << a << " " << b << " ";
    // cout << "3";
    return 0;
}

void solve(){
    int x1, y1, x2, y2, x3, y3; cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    int u1, v1, u2, v2, u3, v3; cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    if (pand(x1, y1, x2, y2, x3, y3, u1, v1, u2, v2, u3, v3)){
        cout << "YES" << endl;
    }else if (pand(x2 + x3 - x1, y2 + y3 - y1, x2, y2, x3, y3, u1, v1, u2, v2, u3, v3)){
        cout << "YES" << endl;
    }else{
        cout << "NO" << endl;
    }
}

int main(){
    int t = 1;
    cin >> t;
    while(t--){
        solve();
    }
}

// 7
// 0 0 1 0 0 1
// 0 0 1 0 0 1
// 0 0 1 0 0 1
// 1 1 1 0 0 1
// 0 0 1 0 0 1
// 1 0 2 0 1 1
// 0 0 2 0 0 2
// 2 2 2 0 0 2
// 0 0 2 0 0 2
// 1 1 3 1 1 3
// 0 0 2 0 0 2
// 2 2 4 2 2 4
// 0 0 2 0 0 2
// 0 0 0 2 2 0
