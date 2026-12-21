#include <bits/stdc++.h>
using namespace std;
typedef unsigned int uint;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef __int128 lll;
typedef __float128 lld;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int MOD = 998244353;
#define len(x) ((int)x.size())
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
template <typename T> using maxpq = priority_queue<T>;
template <typename T> using minpq = priority_queue<T, vector<T>, greater<T>>;

#define NO { cout << "No" << "\n"; return ;}

ll x[3], y[3], u[3], v[3];
ll B;

pll calc(ll u, ll v){
    ll X = y[2] * u - x[2] * v, Y = -y[1] * u + x[1] * v;
    if (X % B != 0 or Y % B != 0) return {1e18, 1e18};
    return {X / B, Y / B};
}

void solve(int tid){
    cin >> x[0] >> y[0] >> x[1] >> y[1] >> x[2] >> y[2];
    cin >> u[0] >> v[0] >> u[1] >> v[1] >> u[2] >> v[2];

    x[1] -= x[0];
    x[2] -= x[0];
    u[0] -= x[0];
    u[1] -= x[0];
    u[2] -= x[0];
    y[1] -= y[0];
    y[2] -= y[0];
    v[0] -= y[0];
    v[1] -= y[0];
    v[2] -= y[0];

    B = x[1] * y[2] - x[2] * y[1];

    auto [p0, q0] = calc(u[0], v[0]);
    if (p0 == 1e18) NO;
    auto [p1, q1] = calc(u[1], v[1]);
    if (p1 == 1e18) NO;
    auto [p2, q2] = calc(u[2], v[2]);
    if (p2 == 1e18) NO;

    if ((-p0 + q0) % 3 != 0) NO;
    if ((-p1 + q1 + 1) % 3 != 0) NO;
    if ((-p2 + q2 + 2) % 3 != 0) NO;

    int d0 = abs(p0 - p1) + abs(q0 - q1);
    int d1 = abs(p0 - p2) + abs(q0 - q2);
    int d2 = abs(p2 - p1) + abs(q2 - q1);
    if (d0 + d1 + d2 == 4 and (p0 != p1 or p1 != p2 or p2 != p0) and (q0 != q1 or q1 != q2 or q2 != q0)) cout << "Yes" << "\n";
    else NO;
}

int main(){
    int t; cin >> t;
    for (int i = 0; i < t; i++) solve(i);
    return 0;
}