#include<bits/stdc++.h>
using namespace std;
#define int long long
using itn = int;
using ll = int64_t;
struct point
{
    __int128 x, y;
    void swp(void) { swap(x, y); y = -y; }
    void apply1(__int128 nx, __int128 ny)
    {
        y = nx * y - ny * x;
        x *= nx;
    }
    void apply2(__int128 nx, __int128 ny)
    {
        x -= nx;
        y -= ny;
    }
    void mul(int cx, int cy) { x *= cx; y *= cy; }
};
int x1, yy1, x2, y2, x3, y3, inf = 1e18;
pair<int, int>wj = {-inf, -inf};
pair<int, int>fc(int a, int b, int c, int d, int e, int f) {
    int z = a * d / __gcd(a, d);
    if(a == 0) {
        if(c % b != 0) return wj;
        int y = c / b;
        if((f - y * e) % d != 0) return wj;
        int x = (f - y * e) / d;
        return {x, y};
    }
    if(d == 0) {
        if(c % b != 0) return wj;
        int y = f / e;
        if((c - y * b) % a != 0) return wj;
        int x = (c - y * b) / a;
        return {x, y};
    }
    a *= z / a; b *= z / a; c *= z / a;
    d *= z / d; e *= z / d; f *= z / f;
    if(b - e == 0 || (c - f) % (b - e) != 0) return wj;
    int y = (c - f) / (b - e);
    if((c - y * b) % a != 0) return wj;
    int x = (c - y * b) / a;
    if(x * d + y * e != f) return wj;
    return {x, y};
}
int getval(point p) {
    int lx1 = (p.x % 3 + 3) % 3, lx2 = (p.y % 3 + 3) % 3;
    if(lx2 == 0) {
        if(lx1 == 0) return 1;
        if(lx1 == 1) return 3;
        if(lx1 == 2) return 2;
    }
    if(lx2 == 1) {
        if(lx1 == 0) return 2;
        if(lx1 == 1) return 1;
        if(lx1 == 2) return 3;
    }
    if(lx2 == 2) {
        if(lx1 == 0) return 3;
        if(lx1 == 1) return 2;
        if(lx1 == 2) return 1;
    }
}
__int128 mymax(__int128 a, __int128 b) 
{
    return a > b ? a : b;
}
__int128 myabs(__int128 a) { return a < 0 ? -a : a; }
signed main() {
    int t; scanf("%lld", &t);
    while(t--) {
        scanf("%lld%lld%lld%lld%lld%lld", &x1, &yy1, &x2, &y2, &x3, &y3);
        int u1, v1, u2, v2, u3, v3;
        scanf("%lld%lld%lld%lld%lld%lld", &u1, &v1, &u2, &v2, &u3, &v3);
        
        point p[3] = {{x1, yy1}, {x2, y2}, {x3, y3}};
        point q[3] = {{u1, v1}, {u2, v2}, {u3, v3}};
        ll d1 = x2-x1, e1 = y2-yy1, d2 = x3-x1, e2 = y3-yy1;
        point vec1 = {d1, e1}, vec2 = {d2, e2};
        auto g = p[0].x, h = p[0].y;
        int i;
        for (i=0; i<3; i++) p[i].apply2(g, h), q[i].apply2(g, h);
        if (vec1.x != 0)
        {
            auto nx = vec1.x, ny = vec1.y;
            vec1.apply1(nx, ny); vec2.apply1(nx, ny);
            for (i=0; i<3; i++) p[i].apply1(nx, ny), q[i].apply1(nx, ny);
            vec1.swp(); vec2.swp();
            for (i=0; i<3; i++) p[i].swp(), q[i].swp();
        }
        assert(vec2.x != 0);
        auto nx = vec2.x, ny = vec2.y;
        vec1.apply1(nx, ny); vec2.apply1(nx, ny);
        for (i=0; i<3; i++) p[i].apply1(nx, ny), q[i].apply1(nx, ny);
        auto x = vec2.x, y = vec1.y;
        assert(vec2.y == 0 and vec1.x == 0);
        for (i=0; i<3; i++) p[i].mul(x>0?1:-1, y>0?1:-1), q[i].mul(x>0?1:-1, y>0?1:-1);
        x = myabs(x); y = myabs(y);
                vector<pair<__int128, __int128>> vec;
        bool flag = true;
        for (i=0; i<3; i++)
        {
            auto pt = q[i];
            auto mx = pt.x / x, my = pt.y / y;
            if (mx * x != pt.x or my * y != pt.y)
            {
                flag = false;
                break;
            }
            else vec.push_back({mx, my});
        }
        if(!flag) {
            printf("No\n");
            continue;
        }
        for(int i = 0; i < 3; i++) {
            p[i].swp(); q[i].swp();
        }
        
        
        // pair<int, int>p[5] = {{0ll, 0ll}, cal(u1, v1), cal(u2, v2), cal(u3, v3)};
        // for(int i = 1; i <= 3; i++) {
        //     printf("%lld %lld %lld\n", i, p[i].x, p[i].y);
        // }
        // if(p[1] == wj || p[2] == wj || p[3] == wj) {
        //     printf("No\n");
        //     continue;
        // }
        // printf("---\n");
        if(getval(p[0]) != 1 || getval(p[1]) != 2 || getval(p[2]) != 3) {
            printf("No\n");
            continue;
        }
        // printf("---\n");
        bool flagg = 0;
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                if(j == i) continue;
                int x = j, y = 3 - i - j;
                if(((p[i].x - 1 == p[x].x || p[i].x + 1 == p[x].x) && p[i].y == p[x].y) && (p[i].x == p[y].x && (p[i].y + 1 == p[y].y || p[i].y - 1 == p[y].y))){
                    flagg = 1;
                    break;
                }
            }
            if(flagg) break;
        }
        if(flagg) printf("Yes\n");
        else printf("No\n");
    } 
}