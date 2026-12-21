#include<bits/stdc++.h>
using namespace std;
using itn = int;
using ll = int64_t;
#define endl '\n'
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
__int128 mymax(__int128 a, __int128 b) 
{
    return a > b ? a : b;
}
__int128 myabs(__int128 a) { return a < 0 ? -a : a; }
int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int $; cin >> $;
    while ($--)
    {
        ll x1, y1, x2, y2, x3, y3; cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        ll u1, v1, u2, v2, u3, v3; cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
        point p[3] = {{x1, y1}, {x2, y2}, {x3, y3}};
        point q[3] = {{u1, v1}, {u2, v2}, {u3, v3}};
        ll d1 = x2-x1, e1 = y2-y1, d2 = x3-x1, e2 = y3-y1;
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
        if (flag)
        {
            __int128 mx = 1; mx = -(mx<<126);
            __int128 my = mx;
            for (i=0; i<3; i++) mx = mymax(mx, vec[i].first), my = mymax(my, vec[i].second);
            int a, b, c, d; a = b = c = d = -1;
            for (i=0; i<3; i++)
            {
                if (vec[i].first < mx-1) flag = false;
                if (vec[i].second < my-1) flag = false;
                if (vec[i].first == mx-1 and vec[i].second == my) a = i;
                if (vec[i].first == mx and vec[i].second == my) b = i;
                if (vec[i].first == mx and vec[i].second == my-1) c = i;
                if (vec[i].first == mx-1 and vec[i].second == my-1) d = i;
            }
            mx--; my--;
            auto sm = mx + my;
            if (b != -1 and d != -1) flag = false;
            auto ord = ((my-mx)%3+3)%3;
            if (b+d+1 != ord) flag = false;
            if ((b+d+2)%3 != a) flag = false;
        }
        cout << (flag ? "Yes" : "No") << endl;
    }
}
