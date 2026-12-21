#include <bits/stdc++.h>

using namespace std;
using ll = __int128;
// using vi = vector<int>;
using vl = vector<ll>;
// using vii = vector<vi>;
using vll = vector<vl>;
using i2 = array<ll, 2>;
using vi2 = vector<i2>;
using vii2 = vector<vi2>;

i2 operator *(const i2 &x, ll y) {
    return {x[0] * y, x[1] * y};
}

i2 operator -(const i2 &x, const i2 &y) {
    return {x[0] - y[0], x[1] - y[1]};
}

i2 operator +(const i2 &x, const i2 &y) {
    return {x[0] + y[0], x[1] + y[1]};
}

void solve() {
    vi2 a(3);
    auto b = a;
    for(int i = 0; i < 3; i ++) {
        long long x, y;
        cin >> x >> y;
        a[i] = {x, y};
    }
    for(int i = 0; i < 3; i ++) {
        long long x, y;
        cin >> x >> y;
        b[i] = {x, y};
    }
    
    vector<vi2> tag(6);
    tag[0] = a;
    for(int i = 0; i < 5; i ++) {
        int x = i % 3;
        int y = (x + 1) % 3;
        int z = (x + 2) % 3;
        tag[i + 1] = tag[i];
        tag[i + 1][x] = tag[i][y] + tag[i][z] - tag[i][x];
    }
    
    i2 dx = a[0] * 2 - a[1] - a[2];
    i2 dy = a[1] * 2 - a[0] - a[2];
    
    auto check = [&b, &dx, &dy](vi2 a) {
        vi2 t;
        for(int i = 0; i < 3; i ++) {
            auto [x, y] = a[i];
            auto [xx, yy] = b[i];
            x -= xx, y -= yy;
            if((x * dy[1] - y * dy[0]) % (dx[0] * dy[1] - dx[1] * dy[0])) {
                return false;
            }
            if((x * dx[1] - y * dx[0]) % (dy[0] * dx[1] - dy[1] * dx[0])) {
                return false;
            }
            ll k1 = (x * dy[1] - y * dy[0]) / (dx[0] * dy[1] - dx[1] * dy[0]);
            ll k2 = (x * dx[1] - y * dx[0]) / (dy[0] * dx[1] - dy[1] * dx[0]);
            t.push_back({k1, k2});
        }
        return t[0] == t[1] && t[1] == t[2];
    };
    
    for(int i = 0; i < 6; i ++) {
        if(check(tag[i])) {
            cout << "Yes\n";
            return;
        }
    }
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    cin >> T;
    while(T --) {
        solve();
    }
    return 0;
}