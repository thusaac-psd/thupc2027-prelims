#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using i128 = __int128;
inline int read()
{
    int s = 0, f = 1;
    char ch = getchar();
    while ((ch < '0' || ch > '9') && ch != EOF)
    {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9')
    {
        s = s * 10 + ch - '0';
        ch = getchar();
    }
    return s * f;
}
struct Point {i64 x, y; Point(i64 x = 0, i64 y = 0) : x(x), y(y) {}};
typedef Point Vector;
Vector operator - (Vector A, Vector B) {return Vector(A.x - B.x, A.y - B.y);}
bool operator < (Vector A, Vector B) {return A.x == B.x ? A.y < B.y : A.x < B.x;}
bool operator == (Vector A, Vector B) {return A.x == B.x && A.y == B.y;}
bool operator != (Vector A, Vector B) {return !(A == B);}
i128 cross(Vector A, Vector B) {return (i128)A.x * B.y - (i128)A.y * B.x;}
void get_edge(Point *p, Vector *a)
{
    a[1] = p[2] - p[3];
    a[2] = p[3] - p[1];
    a[3] = p[1] - p[2];
    sort(a + 1, a + 4);
}
void solve()
{
    Point p[4], q[4];
    Vector a[4], b[4];
    for (int i = 1; i <= 3; ++i) p[i] = {read(), read()};
    for (int i = 1; i <= 3; ++i) q[i] = {read(), read()};
    get_edge(p, a); get_edge(q, b);
    for (int i = 1; i <= 3; ++i)
        if (a[i] != b[i]) {puts("No"); return;}
    Vector u = a[2] - a[1], v = a[3] - a[1], d = q[1] - p[1];
    i128 det = cross(u, v);
    puts(cross(d, v) % det == 0 && cross(u, d) % det == 0 ? "Yes" : "No");
}
int main()
{
    int t = read();
    while (t--) solve();
    return 0;
}