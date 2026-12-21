// 13.29
#include<iostream>
using namespace std;
typedef long long ll;
const ll INF = 0x3f3f3f3f3f3f3f3f;

struct myPair {
    ll x, y;
    inline myPair(int _x = 0, int _y = 0) : x(_x), y(_y) {}
    inline myPair operator-(const myPair &oth) const { return myPair(x - oth.x, y - oth.y); }
    inline ll operator*(const myPair &oth) const { return x * oth.y - y * oth.x; }
    inline bool operator==(const myPair &oth) const { return x == oth.x && y == oth.y; }
};

int T;
myPair a[3], b0[3], b[3];

bool check() {
    for(int t : {0, 1, 2}) {
        for(int i : {0, 1, 2}) b[(i + t) % 3] = b0[i];
        if(a[1] - a[0] == b[1] - b[0] && a[2] - a[1] == b[2] - b[1] && a[0] - a[2] == b[0] - b[2]) {
            myPair e1 = a[1] - a[0], e2 = a[2] - a[0], d = b[0] - a[0];
            ll f = d * e2, g = e1 * d, h = e1 * e2;
            if(f % h || g % h) continue;
            ll p = f / h, q = g / h;
            if(t == ((q - p) % 3 + 3) % 3) return true;
        }
    }
    return false;
}

int main() {

    cin >> T;
    while(T--) {
        for(int i : {0, 1, 2}) cin >> a[i].x >> a[i].y;
        for(int i : {0, 1, 2}) cin >> b0[i].x >> b0[i].y;
        if(check()) { cout << "Yes\n"; continue; }
        a[0].x = a[1].x + a[2].x - a[0].x;
        a[0].y = a[1].y + a[2].y - a[0].y;
        if(check()) { cout << "YeS\n"; continue; }
        cout << "No\n";
    }

    return 0;
}