#include <bits/stdc++.h>
using namespace std;

#define int long long
#ifdef ONLINE_JUDGE
#define debug(...) ((void)0)
#else
void err() { cerr << endl; }
template<typename T, typename... Args>
void err(T x, Args... y) {
    cerr << x << ' ';
    err(y...);
}
#define debug(y...) err(y)
#endif

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

using i128 = __int128;
struct p2 { i128 x, y; };
p2 operator+(p2 a, p2 b) { return {a.x + b.x, a.y + b.y}; };
p2 operator-(p2 a, p2 b) { return {a.x - b.x, a.y - b.y}; }
struct frac {
    i128 x, y;
};

frac operator*(frac a, int k) {
    return {a.x * k, a.y};
}
frac operator+(frac a, frac b) {
    assert(a.y == b.y);
    return {a.x + b.x, a.y};
}
bool operator==(p2 a, p2 b) {
    return a.x == b.x && a.y == b.y;
}

void readp(p2& P) {
    int x, y;
    cin >> x >> y;
    P.x = x, P.y = y;
}

frac M[2][2];

void solve() {
    p2 P1, P2, P3;
    p2 Q1, Q2, Q3;


    readp(P1), readp(P2), readp(P3);
    readp(Q1), readp(Q2), readp(Q3);

    // cin >> P1.x >> P1.y >> P2.x >> P2.y >> P3.x >> P3.y;
    // cin >> Q1.x >> Q1.y >> Q2.x >> Q2.y >> Q3.x >> Q3.y;

    p2 A = P1 - P3;
    p2 B = P2 - P3;

    // A.x, B.x;
    // A.y, B.y;

    i128 det = A.x * B.y - A.y * B.x;
    assert(det != 0);
    M[0][0] = {B.y, det};
    M[1][1] = {A.x, det};
    M[0][1] = {-B.x, det};
    M[1][0] = {-A.y, det};

    // cout << A.x << " " << B.x << "\n";
    // cout << A.y << " " << B.y << endl;

    bool ok = true;
    auto F = [&](p2 A) -> p2 {
        frac x = M[0][0] * A.x + M[0][1] * A.y;
        frac y = M[1][0] * A.x + M[1][1] * A.y;
        if (x.x % x.y != 0 || y.x % y.y != 0) {
            // cout << A.x << ' ' << A.y << ' ' << x.x << ' ' << x.y << ' ' << y.x << ' ' << y.y << '\n';
            ok = false;
            return {0, 0};
        }
        return {x.x / x.y, y.x / y.y};
    };

    Q1 = F(Q1 - P3);
    Q2 = F(Q2 - P3);
    Q3 = F(Q3 - P3);

    // cout << (int)F(P1 - P3).x << ' ' << (int)F(P1 - P3).y << '\n';
    // cout << (int)F(P2 - P3).x << ' ' << (int)F(P2 - P3).y << '\n';
    // cout << (int)F(P3 - P3).x << ' ' << (int)F(P3 - P3).y << '\n';

    if (!ok) {
        cout << "No\n";
        return;
    }

    // cout << (int)Q1.x << ' ' << (int)Q1.y << '\n';
    // cout << (int)Q2.x << ' ' << (int)Q2.y << '\n';
    // cout << (int)Q3.x << ' ' << (int)Q3.y << '\n';

    if ((Q3.x % 3 + 3) % 3 != (Q3.y % 3 + 3) % 3) {
        cout << "No\n";
        return;
    }


    if ((Q2.x % 3 + 3) % 3 == 0) {
        if ((Q2.y % 3 + 3) % 3 != 1) {
            cout << "No\n";
            return;
        }
    }
    else if ((Q2.x % 3 + 3) % 3 == 1) {
        if ((Q2.y % 3 + 3) % 3 != 2) {
            cout << "No\n";
            return;
        }
    }
    else {
        if ((Q2.y % 3 + 3) % 3 != 0) {
            cout << "No\n";
            return;
        }
    }

    if ((Q1.x % 3 + 3) % 3 == 0) {
        if ((Q1.y % 3 + 3) % 3 != 2) {
            cout << "No\n";
            return;
        }
    }
    else if ((Q1.x % 3 + 3) % 3 == 1) {
        if ((Q1.y % 3 + 3) % 3 != 0) {
            cout << "No\n";
            return;
        }
    }
    else {
        if ((Q1.y % 3 + 3) % 3 != 1) {
            cout << "No\n";
            return;
        }
    }
    

    vector<pair<p2, p2>> cand = {
        {Q1 + p2{1, 0}, Q1 + p2{0, 1}},
        {Q1 + p2{1, 0}, Q1 + p2{1, -1}},
        {Q1 + p2{0, -1}, Q1 + p2{1, -1}},
        {Q1 + p2{-1, 1}, Q1 + p2{0, 1}},
        {Q1 + p2{-1, 1}, Q1 + p2{-1, 0}},
        {Q1 + p2{0, -1}, Q1 + p2{-1, 0}},
    };
    for (auto [Fuck, Shit]: cand) {
        if (Q2 == Fuck && Q3 == Shit) {
            cout << "Yes\n";
            return;
        }
    }
    cout << "No\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) solve();
    return 0;
}