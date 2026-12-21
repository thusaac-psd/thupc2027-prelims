#include <bits/stdc++.h>
#define int long long
using namespace std;
struct node {
    int x, y;
}a[4], b[4], c[4];
int t, id[4];
bool fl[4], flag;
bool check() {
    int x = -1;
    for(int sxy = 0; sxy < 3; sxy++) {
        for(int i = 1; i <= 3; i++) c[i] = b[(i + sxy - 1) % 3 + 1];
        bool flag = 0;
        for(int i = 1; i <= 3; i++) for(int j = 1; j <= 3; j++) 
            if(a[i].x - a[j].x != c[i].x - c[j].x || a[i].y - a[j].y != c[i].y - c[j].y) {
                flag = 1;
                break;
            }
        if(flag) continue;
        x = sxy;
        break;
    }
    if(x == -1) return false;
    int A = a[2].x - a[1].x, B = a[3].x - a[1].x, C = c[1].x - a[1].x;
    int D = a[2].y - a[1].y, E = a[3].y - a[1].y, F = c[1].y - a[1].y;
    // printf("%lld %lld %lld %lld %lld %lld\n", A, B, C, D, E, F);
    int xx = A * F - C * D, yy = A * E - B * D;
    if(xx % yy != 0) return false;
    int Y = xx / yy, X;
    if(A) {
        xx = C - Y * B, yy = A;
        if(xx % yy != 0) return false;
        X = xx / yy;
    }
    else {
        xx = F - Y * E, yy = D;
        if(xx % yy != 0) return false;
        X = xx / yy;
    }
    // printf("%lld %lld %lld\n", x, X, Y);
    int ss = 0;
    if(X >= 0) ss = (ss + X) % 3;
    else ss = (ss - X * 2) % 3;
    if(Y >= 0) ss = (ss + Y * 2) % 3;
    else ss = (ss - Y) % 3;
    if(ss % 3 == x) return true;
    return false;
}
void solve() {
    for(int i = 1; i <= 3; i++) scanf("%lld%lld", &a[i].x, &a[i].y);
    for(int i = 1; i <= 3; i++) scanf("%lld%lld", &b[i].x, &b[i].y);
    if(check()) {
        printf("Yes\n");
        return ;
    }
    a[1].x = a[2].x + a[3].x - a[1].x, a[1].y = a[2].y + a[3].y - a[1].y;
    if(check()) printf("Yes\n");
    else printf("No\n");
}
signed main() {
    scanf("%d", &t);
    while(t--) solve();
}