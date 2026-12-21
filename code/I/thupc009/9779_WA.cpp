#include <cstdio>
#include <vector>
using namespace std;
typedef long long L;
struct Point
{
    L x, y;
    Point () { }
    Point (int _x, int _y) : x(_x), y(_y) { }
    void input () { scanf("%lld%lld", &x, &y); }
    Point operator + (Point &_) const
        { return Point(x + _.x, y + _.y); }
    Point operator - (Point &_) const
        { return Point(x - _.x, y - _.y); }
    L operator & (const Point &_) const
        { return x * _.y - y * _.x; }
};
struct Tri
{
    Point a, b, c;
    Tri () { }
    Tri (Point _a, Point _b, Point _c) : a(_a), b(_b), c(_c) { }
    void input () { a.input(), b.input(), c.input(); }
} p, q;
L D;
Point Bx, By;
bool tr (Point &x)
{
    L a = x & By, b = Bx & x;
    if (a % D || b % D) return false;
    x = Point(a / D, b / D);
    return true;
}
bool solve ()
{
    p.input(), q.input();
    Point tmp = p.a;
    p.a = p.a - tmp, p.b = p.b - tmp, p.c = p.c - tmp;
    q.a = q.a - tmp, q.b = q.b - tmp, q.c = q.c - tmp;
    Bx = p.b, By = p.c; D = Bx & By;
    if (!tr(q.a) || !tr(q.b) || !tr(q.c)) return false;
    tmp = q.a;
    if ((q.a.x - q.a.y) % 3) return false;
    q.a = q.a - tmp, q.b = q.b - tmp, q.c = q.c - tmp;
    if (q.b.x == -1 && q.b.y == 1 && ((q.c.x == -1 && q.c.y == 0) || (q.c.x == 0 && q.c.y == 1))) return true;
    if (q.b.x == 0 && q.b.y == -1 && ((q.c.x == -1 && q.c.y == 0) || (q.c.x == 1 && q.c.y == -1))) return true;
    if (q.b.x == 1 && q.b.y == 0 && ((q.c.x == 0 && q.c.y == 1) || (q.c.x == 1 && q.c.y == -1))) return true;
    return false;
}
int main ()
{
    int T; scanf("%d", &T);
    while (T--)
        puts(solve() ? "YES" : "NO");
    return 0;
}