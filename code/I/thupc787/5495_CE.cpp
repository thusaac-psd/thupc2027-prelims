#include <iostream>
using namespace std;

int main() {
    // Your code here
    return 0;
}
#include <bits/stdc++.h>
#define sqr(x) ((x) * (x))

using namespace std;
typedef long long ll;

int T;
ll x[10], y[10], vx[5], vy[5], a[5], b[5];
bool flag;

bool check(int id) {
    ll ex = x[id + 3] - x[id], ey = y[id + 3] - y[id];
    
    return !((vy[2] * ex - vx[2] * ey) % (vx[1] * vy[2] - vy[1] * vx[2])) && !((vy[1] * ex - vx[1] * ey) % (vx[1] * vy[2] - vy[1] * vx[2]));
}

int main() {
    scanf("%d", &T);
    
    while (T--) {
        flag = 1;
        
        for (int i = 1; i <= 6; ++i)
            scanf("%lld %lld", &x[i], &y[i]);
        
        for (int i = 1; i <= 2; ++i) {
            vx[i] = x[i % 3 + 1] + x[(i + 1) % 3 + 1] - 2 * x[i];
            vy[i] = y[i % 3 + 1] + y[(i + 1) % 3 + 1] - 2 * y[i];
        }
        
        for (int i = 1; i <= 3; ++i)
            if (!check(i))
                { flag = 0; break; }
        
        if (!flag)
            { puts("No"); continue; }
        
        for (int i = 1; i <= 3; ++i) {
            a[i] = sqr(x[i] - x[i % 3 + 1]) + sqr(y[i] - y[i % 3 + 1]);
            b[i] = sqr(x[i + 3] - x[i % 3 + 4]) + sqr(y[i + 3] - y[i % 3 + 4]);
        }
        
        sort(a + 1, a + 4);
        sort(b + 1, b + 4);
        
        for (int i = 1; i <= 3; ++i)
            if (a[i] ^ b[i])
                { flag = 0; break; }
        
        if (flag) puts("Yes");
        else puts("No");
    }
    
    return 0;
}