#include <bits/stdc++.h>
using namespace std;
long long px1, py1, px2, py2, px3, py3, qx1, qy1, qx2, qy2, qx3, qy3;
bool isp()
{
    if(px1 - qx1 == px2 - qx2 && px2 - qx2 == px3 - qx3 && py1 - qy1 == py2 - qy2 && py2 - qy2 == py3 - qy3)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px1, cy = qy1 - py1;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx2 == px2 - qx3 && px2 - qx3 == px3 - qx1 && py1 - qy2 == py2 - qy3 && py2 - qy3 == py3 - qy1)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px3, cy = qy1 - py3;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx3 == px2 - qx1 && px2 - qx1 == px3 - qx2 && py1 - qy3 == py2 - qy1 && py2 - qy1 == py3 - qy2)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px2, cy = qy1 - py2;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx1 == px2 - qx2 && px2 - qx3 == px3 - qx2 && py1 - qy1 == py2 - qy3 && py2 - qy3 == py3 - qy2)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px1, cy = qy1 - py1;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx2 == px2 - qx1 && px2 - qx1 == px3 - qx3 && py1 - qy2 == py2 - qy1 && py2 - qy1 == py3 - qy3)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px2, cy = qy1 - py2;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx3 == px2 - qx2 && px2 - qx2 == px3 - qx1 && py1 - qy3 == py2 - qy2 && py2 - qy2 == py3 - qy1)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px3, cy = qy1 - py3;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    px1 = px2 + px3 - px1;
    py1 = py2 + py3 - py1;
    if(px1 - qx1 == px2 - qx2 && px2 - qx2 == px3 - qx3 && py1 - qy1 == py2 - qy2 && py2 - qy2 == py3 - qy3)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px1, cy = qy1 - py1;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx2 == px2 - qx3 && px2 - qx3 == px3 - qx1 && py1 - qy2 == py2 - qy3 && py2 - qy3 == py3 - qy1)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px3, cy = qy1 - py3;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx3 == px2 - qx1 && px2 - qx1 == px3 - qx2 && py1 - qy3 == py2 - qy1 && py2 - qy1 == py3 - qy2)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px2, cy = qy1 - py2;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx1 == px2 - qx2 && px2 - qx3 == px3 - qx2 && py1 - qy1 == py2 - qy3 && py2 - qy3 == py3 - qy2)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px1, cy = qy1 - py1;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx2 == px2 - qx1 && px2 - qx1 == px3 - qx3 && py1 - qy2 == py2 - qy1 && py2 - qy1 == py3 - qy3)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px2, cy = qy1 - py2;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    if(px1 - qx3 == px2 - qx2 && px2 - qx2 == px3 - qx1 && py1 - qy3 == py2 - qy2 && py2 - qy2 == py3 - qy1)
    {
        long long ax = px2 + px3 - 2 * px1, ay = py2 + py3 - 2 * py1;
        long long bx = px1 + px2 - 2 * px3, by = py1 + py2 - 2 * py3;
        long long cx = qx1 - px3, cy = qy1 - py3;
        if((cx * ay - ax * cy) % (bx * ay - ax * by) == 0 && (cx * by - bx * cy) % (ax * by - ay * bx) == 0)
            return 1;
        else
            return 0;
    }
    return 0;
}
int T;
int main()
{
    scanf("%d", &T);
    while(T--)
    {
        scanf("%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld", &px1, &py1, &px2, &py2, &px3, &py3, &qx1, &qy1, &qx2, &qy2, &qx3, &qy3);
        if(isp())
            printf("Yes\n");
        else
            printf("No\n");
    }
    return 0;
}