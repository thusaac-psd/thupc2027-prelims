#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    scanf("%d", &t);
    while(t--)
    {
        long long x1, y1, x2, y2, x3, y3, u1, v1, u2, v2, u3, v3;
        scanf("%lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld", &x1, &y1, &x2, &y2, &x3, &y3, &u1, &v1, &u2, &v2, &u3, &v3);
        long long dx = x2 + x3 - (x1 << 1), dy = y2 + y3 - (y1 << 1);
        long long px = (x2 - x1) * 3, py = (y2 - y1) * 3;
        if(dx < 0)
        {
            dx = -dx;
            dy = -dy;
        }
        if(px < 0)
        {
            px = -px;
            py = -py;
        }
        while(px)
        {
            const long long z = dx / px;
            dx -= z * px;
            dy -= z * py;
            swap(dx, px);
            swap(dy, py);
        }
        if((u1 - x1) % dx || (u2 - x2) % dx || (u3 - x3) % dx)
        {
            puts("No");
            continue;
        }
        if(
            (v1 - y1 - (u1 - x1) / dx * dy) % py || 
            (v2 - y2 - (u2 - x2) / dx * dy) % py || 
            (v3 - y3 - (u3 - x3) / dx * dy) % py
        )
        {
            puts("No");
            continue;
        }
        multiset<pair<long long, long long> > x = {
                make_pair(x1 - x2, y1 - y2), 
                make_pair(x2 - x1, y2 - y1), 
                make_pair(x2 - x3, y2 - y3), 
                make_pair(x3 - x2, y3 - y2), 
                make_pair(x3 - x1, y3 - y1), 
                make_pair(x1 - x3, y1 - y3)
            }, v = {
                make_pair(u1 - u2, v1 - v2), 
                make_pair(u2 - u1, v2 - v1), 
                make_pair(u2 - u3, v2 - v3), 
                make_pair(u3 - u2, v3 - v2), 
                make_pair(u3 - u1, v3 - v1), 
                make_pair(u1 - u3, v1 - v3)
            }
        ;
        if(x == v)
        {
            puts("Yes");
            continue;
        }
        puts("No");
    }
    return 0;
}