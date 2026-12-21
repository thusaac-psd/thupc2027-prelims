#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct node
{
    ll a[3];
    node operator+(node b)
    {
        node res;
        for (int i = 0; i < 3; i++)
            res.a[i] = a[i] + b.a[i];
        return res;
    }
    node operator-(node b)
    {
        node res;
        for (int i = 0; i < 3; i++)
            res.a[i] = a[i] - b.a[i];
        return res;
    }
    bool operator<(const node &b) const
    {
        array<ll, 3> p, q;
        for (int i = 0; i < 3; i++)
            p[i] = a[i];
        for (int i = 0; i < 3; i++)
            q[i] = b.a[i];
        return p < q;
    }
    void out() { cout << a[0] << " " << a[1] << " " << a[2] << " "; }
};

set<tuple<node, node, node>> S;
vector<tuple<node, node, node>> a;
mt19937 rng(time(0));

struct P
{
    ll x, y;
    P operator+(const P &b) const
    {
        P res;
        res.x = x + b.x;
        res.y = y + b.y;
        return res;
    }
    P operator-(const P &b) const
    {
        P res;
        res.x = x - b.x;
        res.y = y - b.y;
        return res;
    }
    bool operator==(const P &o)
    {
        return x == o.x && y == o.y;
    }
    void out() { cerr << x << " " << y << endl; }
};
ll cross(P a, P b)
{
    return a.x * b.y - a.y * b.x;
}

void solve()
{
    P A, B, C;
    cin >> A.x >> A.y >> B.x >> B.y >> C.x >> C.y;
    P X = B - A, Y = C - A;
    P U, V, W;
    cin >> U.x >> U.y >> V.x >> V.y >> W.x >> W.y;
    U = U - A, V = V - A, W = W - A;
    ll det = cross(X, Y);
    ll lambda = cross(U, Y), mu = cross(X, U);
    // X.out(), Y.out(), U.out();
    // cerr << "?" << det << " " << lambda << " " << mu << endl;
    if (lambda % det || mu % det)
    {
        cout << "NO" << '\n';
        return;
    }
    lambda /= det, mu /= det;
    if ((lambda - mu) % 3)
    {
        cout << "NO" << '\n';
        return;
    }
    // (U+X).out(), (U+X-Y).out();
    if (V == U + X && W == U + Y)
    {
        // cerr << "!" << endl;
        cout << "YES" << '\n';
    }
    else if (V == U - X + Y && W == U + Y)
    {
        cout << "YES" << '\n';
    }
    else if (V == U - X + Y && W == U - X)
    {
        cout << "YES" << '\n';
    }
    else if (V == U - Y && W == U - X)
    {
        cout << "YES" << '\n';
    }
    else if (V == U - Y && W == U + X - Y)
    {
        cout << "YES" << '\n';
    }
    else if (V == U + X && W == U + X - Y)
    {
        // cerr << "!" << endl;
        cout << "YES" << '\n';
    }
    else
    {
        cout << "NO" << '\n';
    }
}

int main()
{
    ios::sync_with_stdio(false), cin.tie(0);
    int T = 1;
    cin >> T;
    while (T--)
        solve();
}