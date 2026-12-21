#include <bits/stdc++.h>
#define int long long
#define getchar getchar_unlocked
using namespace std;

inline int read()
{
	int x = 0, f = 1; char ch = getchar();
	while (ch < '0' || ch > '9') { if (ch == '-') f = -1; ch = getchar(); }
	while (ch >= '0' && ch <= '9') { x = x * 10 + ch - 48; ch = getchar(); }
	return x * f;
}

struct Point { int x, y; };
Point operator - (Point a, Point b) { return {a.x - b.x, a.y - b.y}; }
int cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
int mod3(int x) { return (x % 3 + 3) % 3; }

int T;

void solve()
{
    Point p[4], q[4];
    for (int i = 1; i <= 3; i++) p[i].x = read(), p[i].y = read();
    for (int i = 1; i <= 3; i++) q[i].x = read(), q[i].y = read();
    int d = cross(p[2] - p[1], p[3] - p[1]), e = cross(q[2] - q[1], q[3] - q[1]);
    int a[4], b[4], c[4];
    for (int i = 1; i <= 3; i++)
    {
        int u = cross(q[i] - p[1], p[3] - p[1]);
        int v = cross(p[2] - p[1], q[i] - p[1]);
        if (u % d != 0 || v % d != 0)
        {
            puts("No");
            return ;
        }
        b[i] = u / d;
        c[i] = v / d;
        a[i] = 1 - b[i] - c[i];
    }
    if (d != e && d != -e)
    {
        puts("No");
        return ;
    }
    int s1 = mod3(a[1] + a[2] + a[3]);
    int s2 = mod3(b[1] + b[2] + b[3]);
    int s3 = mod3(c[1] + c[2] + c[3]);
    if (s1 != s2 || s2 != s3)
    {
        puts("No");
        return ;
    }
    puts("Yes");
    return ;
}

signed main()
{
	T = read();
    while (T--) solve();
	return 0;
}