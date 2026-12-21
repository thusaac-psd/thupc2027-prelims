#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;
using vii = vector<vi>;
using vll = vector<vl>;
using i2 = array<ll, 2>;
using vi2 = vector<i2>;
using vii2 = vector<vi2>;

void solve() {
    vi2 a(3);
    auto b = a;
    for(int i = 0; i < 3; i ++) {
        cin >> a[i][0] >> a[i][1];
    }
    for(int i = 0; i < 3; i ++) {
        cin >> b[i][0] >> b[i][1];
    }
    auto P = [&](ll x) {
        return x * x;
    };
    vl ea(3), eb(3);
    for(int i = 0; i < 3; i ++) {
        for(int j = 0; j < i; j ++) {
            ea.push_back(P(a[i][0] - a[j][0]) + P(a[i][1] - a[j][1]));
            eb.push_back(P(b[i][0] - b[j][0]) + P(b[i][1] - b[j][1]));
        }
    }
    sort(ea.begin(), ea.end());
    sort(eb.begin(), eb.end());
    for(int i = 0; i < 3; i ++) {
        if(ea[i] != eb[i]) {
            cout << "No\n";
            return;
        }
    }
    
    vector<vi2> tag(6);
    tag[0] = a;
    for(int i = 0; i < 5; i ++) {
        int x = i % 3;
        int y = (x + 1) % 3;
        int z = (x + 2) % 3;
        tag[i + 1] = tag[i];
        tag[i + 1][x] = {tag[i][y][0] + tag[i][z][0] - tag[i][x][0], tag[i][y][1] + tag[i][z][1] - tag[i][x][1]};
    }
    
    
    i2 dx = {a[0][0] * 2 - a[1][0] - a[2][0], a[0][1] * 2 - a[1][1] - a[2][1]};
    i2 dy = {a[1][0] * 2 - a[2][0] - a[0][0], a[1][1] * 2 - a[2][1] - a[0][1]};
    
    auto check = [&b, &dx, &dy](vi2 a) {
        set<i2> t;
        for(int i = 0; i < 3; i ++) {
            auto [x, y] = a[i];
            auto [xx, yy] = b[i];
            x -= xx, y -= yy;
            if((1ll * x * dy[1] - 1ll * y * dy[0]) % (1ll * dx[0] * dy[1] - 1ll * dx[1] * dy[0])) {
                return false;
            }
            if((1ll * x * dx[1] - 1ll * y * dx[0]) % (1ll * dy[0] * dx[1] - 1ll * dy[1] * dx[0])) {
                return false;
            }
            ll k1 = (1ll * x * dy[1] - 1ll * y * dy[0]) / (1ll * dx[0] * dy[1] - 1ll * dx[1] * dy[0]);
            ll k2 = (1ll * x * dx[1] - 1ll * y * dx[0]) / (1ll * dy[0] * dx[1] - 1ll * dy[1] * dx[0]);
            t.insert({k1, k2});
        }
        return t.size() == 1;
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