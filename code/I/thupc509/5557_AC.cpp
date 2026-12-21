#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
struct vec{
    ll x, y;
    vec() = default;
    vec(ll x, ll y): x(x), y(y) {}
    ll len_sqr() const { return x * x + y * y; }
}a1, a2, a3, b1, b2, b3;
vec operator-(const vec &a, const vec &b){
    return {a.x - b.x, a.y - b.y};
}
ll operator*(const vec &a, const vec &b){
    return a.x * b.y - a.y * b.x;
}
int t;
int main(){
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> t;
    while(t--){
        cin >> a1.x >> a1.y >> a2.x >> a2.y >> a3.x >> a3.y;
        cin >> b1.x >> b1.y >> b2.x >> b2.y >> b3.x >> b3.y;
        a2 = a2 - a1, a3 = a3 - a1;
        b1 = b1 - a1, b2 = b2 - a1, b3 = b3 - a1;
        bool ok = true;
        auto decomp = [&](const vec &x) -> vec {
            if((x * a3) % (a2 * a3) || (a2 * x) % (a2 * a3)) ok = false;
            return {(x * a3) / (a2 * a3), (a2 * x) / (a2 * a3)};
        };
        b1 = decomp(b1), b2 = decomp(b2), b3 = decomp(b3);
        // cerr << ok << endl;
        // cerr << b1.x << ' ' << b1.y << ' ' << b2.x << ' ' << b2.y << ' ' << b3.x << ' ' << b3.y << endl;
        if(!ok) { cout << "No\n"; continue; }
        if((b1.x - b1.y) % 3 != 0 || ((b2.x - b2.y) % 3 + 3) % 3 != 1 || ((b3.x - b3.y) % 3 + 3) % 3 != 2){
            cout << "No\n";
            continue;
        }
        if(max({abs(b1.x - b2.x), abs(b1.x - b3.x), abs(b2.x - b3.x),
                abs(b1.y - b2.y), abs(b1.y - b3.y), abs(b2.y - b3.y)}) > 1){
            cout << "No\n";
            continue;
        }
        cout << "Yes\n";
    }
    return 0;
}