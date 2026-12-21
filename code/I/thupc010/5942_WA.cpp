#include <bits/stdc++.h>

using namespace std;
using ll = __int128_t;

struct Vector2 {
    ll x, y;
    Vector2 operator+ (const Vector2 &rhs) {return (Vector2){x + rhs.x, y + rhs.y};}
    Vector2 operator- (const Vector2 &rhs) {return (Vector2){x - rhs.x, y - rhs.y};}
    Vector2 operator* (ll &k) {return (Vector2){x * k, y * k};}
    bool operator== (const Vector2 &rhs) {return x == rhs.x && y == rhs.y;}
    bool operator!= (const Vector2 &rhs) {return !(*this == rhs);}
};

void solve() {
    vector<Vector2> A(3), B(3);
    for (int i = 0; i < 3; ++ i) {
        int x, y;
        cin >> x >> y;
        A[i].x = x;
        A[i].y = y;
    }
    for (int i = 0; i < 3; ++ i) {
        int x, y;
        cin >> x >> y;
        B[i].x = x;
        B[i].y = y;
    }

    Vector2 X1 = A[1] - A[0], X2 = A[2] - A[0];

    auto calc = [&](Vector2 Y) {
        ll D = X1.x * X2.y - X1.y * X2.x, D1 = Y.x * X2.y - Y.y * X2.y, D2 = X1.x * Y.y - X1.y * Y.x;
        return make_pair(D1 / D, D2 / D);
        
    };

    for (int i = 0; i < 3; ++ i) {
        Vector2 del = B[i] - A[0];
        auto [tot1, tot2] = calc(del);
        int ids = (((tot1 - tot2) % 3) + 3) % 3;
        int flag = 0;
        for (int j = 0; j < 3; ++ j) if(A[j] + X1 * tot1 + X2 * tot2 != B[(j + ids) % 3]) flag = 1;
        if(flag) continue;
        return cout << "Yes\n", []{}();
    }

    A[0] = A[1] + A[2] - A[0];
    X1 = A[1] - A[0], X2 = A[2] - A[0];

    for (int i = 0; i < 3; ++ i) {
        Vector2 del = B[i] - A[0];
        auto [tot1, tot2] = calc(del);
        int ids = (((tot1 - tot2) % 3) + 3) % 3;
        int flag = 0;
        for (int j = 0; j < 3; ++ j) if(A[j] + X1 * tot1 + X2 * tot2 != B[(j + ids) % 3]) flag = 1;
        if(flag) continue;
        return cout << "Yes\n", []{}();
    }

    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T;
    cin >> T;
    while(T --) solve();
}