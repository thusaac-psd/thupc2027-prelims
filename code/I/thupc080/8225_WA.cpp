#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
int x[4], y[4], u[4], v[4];
int dx[] = {1, 1, 0, -1, -1, 0}, dy[] = {0, -1, -1, 0, 1, 1};

int main()
{
    int t;
    cin >> t;
    while(t --)
    {
        scanf("%d%d%d%d%d%d", &x[1], &y[1], &x[2], &y[2], &x[3], &y[3]);
        scanf("%d%d%d%d%d%d", &u[1], &v[1], &u[2], &v[2], &u[3], &v[3]);
        LL gx1 = x[2] - x[1], gx2 = x[3] - x[1], gy1 = y[2] - y[1], gy2 = y[3] - y[1];
        LL hx1 = u[2] - u[1], hx2 = u[3] - u[1], hy1 = v[2] - v[1], hy2 = v[3] - v[1];
        bool flag = false;
        for(int k = 0; k < 6; k ++)
        {
            int k1 = dx[((k + 1) / 2 * 2) % 6], k2 = dy[((k + 1) / 2 * 2) % 6];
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
        // gx1 x + gx2 y = u[1]
        // gy1 x + gy2 y = v[1]
        LL v1 = (gx1 * gy2 - gy1 * gx2), v2 = u[1] * gy2 - v[1] * gy1;
        if(v2 % v1)
        {
            puts("No");
            continue;
        }
        LL vx = v2 / v1, vy;
        if(gx2)
        {
            v1 = (LL)u[1] - gx1 * vx;
            if(v1 % gx2)
            {
                puts("No");
                continue;
            }
            vy = v1 / gx2;
        }
        else
        {
            v1 = (LL)v[1] - gx2 * vx;
            if(v1 % gx1)
            {
                puts("No");
                continue;
            }
            vy = v1 / gx1;
        }
        int pos = ((vy - vx) % 3 + 3) % 3;
        if(pos)
        {
            puts("No");
            continue;
        }
        puts("Yes");
    }
    return 0;
}