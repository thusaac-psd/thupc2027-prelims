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
    bool operator< (const Vector2 &rhs) {return x < rhs.x || (x == rhs.x && y < rhs.y);}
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
        ll D = X1.x * X2.y - X1.y * X2.x, D1 = Y.x * X2.y - Y.y * X2.x, D2 = X1.x * Y.y - X1.y * Y.x;
        return (Vector2){D1 / D, D2 / D};
    };

    vector<Vector2> _A(3), _B(3);
    _A[0] = (Vector2){0, 0};
    _A[1] = (Vector2){1, 0};
    _A[2] = (Vector2){0, 1};


    for (int i = 0; i < 3; ++ i) {
        Vector2 del = B[i] - A[0];
        _B[i] = calc(del);
        if(A[0] + X1 * _B[i].x + X2 * _B[i].y != B[i]) return cout << "No\n", []{}();
        if(((_B[i].x - _B[i].y) % 3 + 3) % 3 != i) return cout << "No\n", []{}();
    }

    sort(_B.begin(), _B.end());

    do
    {
        // cerr << "121\n";
        if(_B[0] + (Vector2){1, 0} == _B[1] && _B[0] + (Vector2){0, 1} == _B[2]) return cout << "Yes\n", []{}();
        if(_B[0] + (Vector2){-1, 0} == _B[1] && _B[0] + (Vector2){0, -1} == _B[2]) return cout << "Yes\n", []{}();
    } while (next_permutation(_B.begin(), _B.end()));

    // cerr << "\n";
    
    return cout << "No\n", []{}();
    
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    int T;
    cin >> T;
    while(T --) solve();
}