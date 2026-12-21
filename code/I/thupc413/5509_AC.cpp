#include<bits/stdc++.h>

#define int long long

#define vc vector
#define pb emplace_back
#define pii pair<int, int>
#define mkp make_pair
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define lep(i, a, b) for(int i = (a); i >= (b); --i)

using namespace std;

mt19937 gen(chrono::system_clock::now().time_since_epoch().count());

inline int read() {
        int x = 0, w = 0;
        char ch = getchar();
        while(!isdigit(ch)) w |= (ch == '-'), ch = getchar();
        while(isdigit(ch)) x = x * 10 + (ch ^ 48), ch = getchar();
        return w ? -x : x;
}

struct Point {
        int x, y;
        Point operator - (const Point &a) { return Point {x - a.x, y - a.y}; }
        Point operator + (const Point &a) { return Point {x + a.x, y + a.y}; }
        Point mul (int c) { return Point {c * x, c * y}; }
        inline int sq () { return x * x + y * y; }
} p[4], q[4];

inline void testcase () {
        rep (i, 0, 2) cin >> p[i].x >> p[i].y;
        rep (i, 0, 2) cin >> q[i].x >> q[i].y;

        {
                vc <int> lp, lq;
                rep (i, 0, 2) {
                        lp.pb ((p[i] - p[(i + 1) % 3]).sq ());
                        lq.pb ((q[i] - q[(i + 1) % 3]).sq ());
                }
                sort (lp.begin (), lp.end ());
                sort (lq.begin (), lq.end ());
                rep (i, 0, 2) 
                        if (lp[i] != lq[i]) return cout << "No\n", void ();
        }

        Point u = p[1] + p[2] - p[0].mul (2);
        Point v = p[0] + p[2] - p[1].mul (2);

        auto check = [&] (Point a) -> int {
                int k = abs (u.x * v.y - u.y * v.x);
                assert (k != 0);
                if ((a.x * u.y - a.y * u.x) % k != 0) return 0;
                if ((a.x * v.y - a.y * v.x) % k != 0) return 0;
                return 1;
        } ;

        rep (i, 0, 2) if (! check (p[i] - q[i])) return cout << "No\n", void ();
        cout << "Yes\n";
}

signed main() {
        ios :: sync_with_stdio (0);
        cin.tie (0);
        int t; cin >> t; while (t --) testcase ();
        return 0;
}