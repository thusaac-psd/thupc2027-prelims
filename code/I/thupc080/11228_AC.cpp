#include<bits/stdc++.h>
using namespace std;

typedef __int128 LL;
LL x[4], y[4], u[4], v[4];
int dx[] = {1, 1, 0, -1, -1, 0}, dy[] = {0, -1, -1, 0, 1, 1};

LL read()
{
    LL ret = 0;
    int f = 1;
    char c = getchar();
    while(c > '9' || c < '0')
    {
        if(c == '-') f = -1;
        c = getchar();
    }
    while(c >= '0' && c <= '9') ret = ret * 10 + (c ^ 48), c = getchar();
    return ret * f;
}

void print(LL v)
{
    if(v < 0) v = -v, putchar('-');
    if(v > 9) print(v / 10);
    putchar(v % 10 + '0');
}

int main()
{
    // freopen("code.in", "r", stdin);
    // freopen("code.out", "w", stdout);
    int t;
    cin >> t;
    while(t --)
    {
        x[1] = read(), y[1] = read(), x[2] = read(), y[2] = read(), x[3] = read(), y[3] = read();
        u[1] = read(), v[1] = read(), u[2] = read(), v[2] = read(), u[3] = read(), v[3] = read();
        // print(x[1]), putchar('\n');
        // scanf("%lld%lld%lld%lld%lld%lld", &x[1], &y[1], &x[2], &y[2], &x[3], &y[3]);
        // scanf("%lld%lld%lld%lld%lld%lld", &u[1], &v[1], &u[2], &v[2], &u[3], &v[3]);
        LL gx1 = x[2] - x[1], gx2 = x[3] - x[1], gy1 = y[2] - y[1], gy2 = y[3] - y[1];
        LL hx1 = u[2] - u[1], hx2 = u[3] - u[1], hy1 = v[2] - v[1], hy2 = v[3] - v[1];

        bool flag = false;
        for(int k = 0; k < 6; k ++)
        {
            LL k1 = dx[((k + 1) / 2 * 2) % 6], k2 = dy[((k + 1) / 2 * 2) % 6];
            bool fl = true;
            if(k1 * gx1 + k2 * gx2 != hx1 || k1 * gy1 + k2 * gy2 != hy1) fl = false;
            k1 = dx[(k / 2 * 2 + 1) % 6], k2 = dy[(k / 2 * 2 + 1) % 6];
            if(k1 * gx1 + k2 * gx2 != hx2 || k1 * gy1 + k2 * gy2 != hy2) fl = false;
            flag |= fl;
        }
        if(!flag)
        {
            puts("No");
            continue;
        }
        // cerr << "qwq" << endl;
        LL c1 = u[1] - x[1], c2 = v[1] - y[1];
        // gx1 x + gx2 y = c1
        // gy1 x + gy2 y = c2
        LL v1 = (gx1 * gy2 - gy1 * gx2), v2 = c1 * gy2 - c2 * gx2;
        if(v2 % v1)
        {
            puts("No");
            continue;
        }
        // cerr << "wqwq" << endl;
        LL vx = v2 / v1, vy;
        // cerr << gx1 << " " << gx2 << " " << c1 << " " << gy1 << " " << gy2 << " " << c2 << endl;
        if(gx2)
        {
            v1 = c1 - gx1 * vx;
            if(v1 % gx2)
            {
                puts("No");
                continue;
            }
            vy = v1 / gx2;
        }
        else
        {
            v1 = c2 - gy1 * vx;
            if(v1 % gy2)
            {
                puts("No");
                continue;
            }
            vy = v1 / gy2;
        }
        // cerr << "qwq" << endl;
        LL pos = ((vy - vx) % 3 + 3) % 3;
        if(pos)
        {
            puts("No");
            continue;
        }
        puts("Yes");
    }
    return 0;
}