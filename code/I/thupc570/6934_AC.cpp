#include <bits/stdc++.h>

#define int long long

using namespace std;

struct point
{
    int x, y;

    friend point operator - ( point a, point b )
    {
        point ret;
        ret.x = a.x - b.x;
        ret.y = a.y - b.y;
        return ret;
    }

    friend point operator + ( point a, point b )
    {
        point ret;
        ret.x = a.x + b.x;
        ret.y = a.y + b.y;
        return ret;
    }

    friend bool operator == ( point a, point b )
    {
        return (a.x == b.x) && (a.y == b.y);
    }
};

point flip ( point p1, point p2, point p3 )
{
    return p2 + p3 - p1;
}

int cross ( point a, point b )
{
    return a.x * b.y - a.y * b.x;
}

void solve()
{
    point p1, p2, p3;
    point q1, q2, q3;

    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
    cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;

    bool ans = false;

    point a = flip( p1, p2, p3 ) - p1 ;
    point p22 = flip( p2, p1, p3 );
    point b = flip( p1, p22, p3 ) - p1 ;

    point dis = q1 - p1;

    int k1 = cross( b, a );
    int d1 = cross( dis, a );
    int d2 = cross( dis, b );

    if ( d1 % k1 == 0 && d2 % k1 == 0 )
        ans = true;
    
    vector<point> p(7);

    p[1] = q1 + ( p2 - p1 );
    p[2] = p[1] + ( p3 - p2 );
    p[3] = p[2] + ( p1 - p2 );
    p[4] = p[3] + ( p1 - p3 );
    p[5] = p[4] + ( p2 - p3 );
    p[6] = p[5] + ( p2 - p1 );

    point f = p[6] + p3 - p1;

    if ( ans == false )
        return cout << "No\n", void();

    for ( int i = 1; i <= 5; i+= 2 )
    {
        int pre = i == 1 ? 6 : i - 1;
        int nxt = i + 1;

        if ( p[i] == q2 && p[pre] == q3 )
            return cout << "Yes\n", void(); 
        if ( p[i] == q2 && p[nxt] == q3 )
            return cout << "Yes\n", void(); 
    }

    cout << "No\n"; 
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T = 1;
    cin >> T;

    while ( T-- )
        solve();

    return 0;
}