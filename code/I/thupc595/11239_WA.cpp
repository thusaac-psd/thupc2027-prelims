#include <bits/stdc++.h>
using namespace std;
#define forr(i, a, b) for(int i = a; i <= b; ++i)
#define forl(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;

struct Point{
    ll x, y;

    ll operator*(Point b){
        return x * b.y - y * b.x;
    }

    Point operator+(Point b){
        return {x + b.x, y + b.y};
    }
    
    Point operator-(Point b){
        return {x - b.x, y - b.y};
    }

    bool operator!=(Point b){
        return !(x == b.x && y == b.y);
    }
};

bool pand(Point I, Point J, Point K, Point u1, Point u2, Point u3){
    Point U = J - I, V = K - I;
    if (U != u2 - u1 || V != u3 - u1){
        // cout << "1"; 
        return 0;
    }
    ll di = (U * V);
    // cout << di << endl;
    // cout << abs(U * u1) << endl;
    // cout << abs(u1 * V) << endl;
    Point X = {u1.x - I.x, u1.y - I.y};
    if (abs(U * X) % abs(di) != 0 || abs(X * V) % abs(di) != 0) {
        // cout << "2";
        return 0;
    }
    ll a = (U * X) / di, b = (X * V) / di;
    if (abs(a - b) % 3 == 0) return 1;
    // cout << a << " " << b << " ";
    // cout << "3";
    return 0;
}

void solve(){
    ll x1, y1, x2, y2, x3, y3; cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    ll u1, v1, u2, v2, u3, v3; cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    if (pand({x1, y1}, {x2, y2}, {x3, y3}, {u1, v1}, {u2, v2}, {u3, v3})){
        cout << "YES" << endl;
    }else if (pand({x2 + x3 - x1, y2 + y3 - y1}, {x2, y2}, {x3, y3}, {u1, v1}, {u2, v2}, {u3, v3})){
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
