#include <bits/stdc++.h>
#define ll long long
#define lll __int128
using namespace std;
int T, d[3];
struct node {
    int x, y;
    node() {x = y = 0;}
    node(int _x, int _y) {
        x = _x, y = _y;
    }
}a[3], b[3], c[3];
inline node operator + (const node &x, const node &y) {
    return node(x.x + y.x, x.y + y.y);
}
inline node operator - (const node &x, const node &y) {
    return node(x.x - y.x, x.y - y.y);
}
inline bool operator == (const node &x, const node &y) {
    return x.x == y.x && x.y == y.y;
}
inline bool chk(vector<int> p) {
    for(int i = 0; i < 3; i++) c[i] = b[p[i]] - a[i], d[i] = (p[i] - i + 3) % 3;
    if(c[0] == c[1] && c[1] == c[2] && d[0] == d[1] && d[1] == d[2]) ;
    else return false;
    int rx = (a[2] - a[1]).x, ry = (a[2] - a[1]).y;
    int dx = (a[2] - a[0]).x, dy = (a[2] - a[0]).y;
    int X = c[0].x, Y = c[0].y;
    // a * rx + b * dx = X
    // a * ry + b * dy = Y

    
    // a * rx * dy + b * dx * dy = X * dy
    // a * ry * dx + b * dy * dx = Y * dx

    lll P = 1ll * X * dy - 1ll * Y * dx;
    lll Q = 1ll * rx * dy - 1ll * ry * dx;
    assert(Q != 0);
    if(P % Q != 0) return false;
    lll a = P / Q;
    if(dx) {
        P = X - 1ll * a * rx, Q = dx;
        if(P % Q != 0) return false;
    }
    else {
        P = Y - 1ll * a * ry, Q = dy;
        if(P % Q != 0) return false;
    }
    lll b = P / Q;
    assert(a * rx + b * dx == X);
    assert(a * ry + b * dy == Y);
    int delt = ((a - b) % 3 + 3) % 3;
    return delt == d[0];
}
inline bool solve() {
    for(int i = 0; i < 3; i++) scanf("%d%d", &a[i].x, &a[i].y);
    for(int i = 0; i < 3; i++) scanf("%d%d", &b[i].x, &b[i].y);
    vector<int> p = {0, 1, 2};
    do {
        if(chk(p)) return true;
        
    }while(next_permutation(p.begin(), p.end()));
    a[2] = a[0] + a[1] - a[2];
    p = vector<int>{0, 1, 2};
    do {
        if(chk(p)) return true;
    }while(next_permutation(p.begin(), p.end()));
    
    return false;
}
int main() {
    // freopen("data.in", "r", stdin);
    // freopen("code.out", "w", stdout);
    scanf("%d", &T);
    while(T--) {
        puts(solve() ? "Yes" : "No");
    }
    return 0;
}