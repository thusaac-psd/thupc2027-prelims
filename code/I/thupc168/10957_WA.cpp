#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define endl '\n'
constexpr int N = 1e6 + 10;
constexpr int M = 5e3 + 10;
constexpr int MOD = 998244353;
constexpr int INF = 1e18;
int T;
inline int qpow(int x, int y, int mod){
    int res = 1;
    while(y){
        if(y & 1) res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
inline int inv(int x, int mod){
    return qpow(x, mod - 2, mod);
}
int a[N];
const double pi = acos(-1.0);
const double eps = 1e-8;
inline int sgn(int x){
    if(abs(x) < eps){
        return 0;
    }else{
        return x < 0 ? -1 : 1;
    }
}
struct Point{
    int x, y;
    Point(){}
    Point(int x, int y):x(x), y(y){}
    Point operator - (Point B){
        return Point(x - B.x, y - B.y);
    }
    Point operator + (Point B){
        return Point(x + B.x, y + B.y);
    }
    Point operator * (int k){
        return Point(k * x, y * k);
    }
    bool operator == (Point B){
        return (sgn(x - B.x) == 0 && sgn(y - B.y) == 0);
    }
}pre[10], now[10], ans[10];
inline int cross(Point A, Point B){ // 两个向量
    return A.x * B.y - A.y * B.x;
}
struct Line{
    Point p1, p2;
    Line(){}
    Line(Point p1, Point p2):p1(p1), p2(p2){};
};
inline int check(Point p, Line v){
    int c = sgn(cross(p - v.p1, v.p2 - v.p1));
    if(c < 0)return -1;
    if(c > 0)return 1;
    return 0;
}
inline int get(Line A, Line B, Point d, Point p){
    int l = -2e9 - 1;
    int r = 2e9 + 1;
    int res = INF;
    while(l <= r){
        int mid = (l + r) / 2;
        Point now1 = p - (d * mid);
        int result1 = check(now1, A);
        // if(result1 == 0){
        //     return mid;
        // }
        Point now2 = p - (d * l);
        int result2 = check(now2, A);
        // if(result2 == 0){
        //     return l;
        // }
        if(result1 * result2 > 0){
            l = mid + 1;
        }else {
            r = mid - 1;
            res = mid;
        }
    }
    return res;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> T;
    while(T--){
        int x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        pre[1] = {x1, y1};
        pre[2] = {x2, y2};
        pre[3] = {x3, y3};
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        now[1] = {x1, y1};
        now[2] = {x2, y2};
        now[3] = {x3, y3};
        // 先考虑1号点的正确性
        Line A = {pre[1], pre[2]};
        Line B = {pre[1], pre[3]};
        Point d = pre[3] - pre[2];
        Point p1 = now[1] - pre[1];
        Point c = pre[2] - pre[1];
        // now[1] - pre[1] == k1 * A + k2 * B
        // 二分k2的值, 就是不断的加入 A - B
        int res1 = get(A, B, d, p1);
        if(res1 > 1e10){
            cout << "NO" << endl;
            continue;
        }
        p1 = p1 - d * res1;
        if(c.x && (p1.x % c.x) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.y && (p1.y % c.y) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.x && c.y && (p1.x / c.x) != (p1.y / c.y)){
            cout << "NO" << endl;
            continue;
        }
        int k1 = (c.x ? p1.x / c.x : p1.y / c.y) - res1;
        ans[1] = {k1, res1};
        int cnt1 = (k1 % 3 + 3) % 3;
        int cnt2 = (res1 % 3 + 3) % 3;
        if(cnt1 != cnt2){
            cout << "NO" << endl;
            continue;
        }
        // 先考虑2号点的正确性
        // A = {pre[2], pre[1]};
        // B = {pre[2], pre[3]};
        // Point d2 = pre[1] - pre[3];
        Point p2 = now[2] - pre[2];
        // Point c2 = pre[1] - pre[2];
        int res2 = get(A, B, d, p2);
        if(res2 > 1e10){
            cout << "NO" << endl;
            continue;
        }
        p2 = p2 - d * res2;
        if(c.x && (p2.x % c.x) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.y && (p2.y % c.y) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.x && c.y && (p2.x / c.x) != (p2.y / c.y)){
            cout << "NO" << endl;
            continue;
        }
        int k2 = (c.x ? p2.x / c.x : p2.y / c.y) - res2 + 1;
        ans[2] = {k2, res2};
        // 先考虑3号点的正确性
        // A = {pre[3], pre[1]};
        // B = {pre[3], pre[2]};
        // Point d3 = pre[1] - pre[2];
        Point p3 = now[3] - pre[3];
        // Point c3 = pre[1] - pre[3];
        int res3 = get(A, B, d, p3);
        if(res3 > 1e10){
            cout << "NO" << endl;
            continue;
        }
        p3 = p3 - d * res3;
        if(c.x && (p3.x % c.x) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.y && (p3.y % c.y) != 0){
            cout << "NO" << endl;
            continue;
        }
        if(c.x && c.y && (p3.x / c.x) != (p3.y / c.y)){
            cout << "NO" << endl;
            continue;
        }
        int k3 = (c.x ? p3.x / c.x : p3.y / c.y) - res3;
        res3++;
        ans[3] = {k3, res3};
        if((ans[2] - ans[1] == Point(1, 0)) && (ans[3] - ans[1] == Point(0, 1) || ans[3] - ans[1] == Point(1, -1))){
            cout << "YES" << endl;
        }else if((ans[2] - ans[1] == Point(-1, 1)) && (ans[3] - ans[1] == Point(-1, 0) || ans[3] - ans[1] == Point(0, 1))){
            cout << "YES" << endl;
        }else if((ans[2] - ans[1] == Point(0, -1)) && (ans[3] - ans[1] == Point(-1, 0) || ans[3] - ans[1] == Point(1, -1))){
            cout << "YES" << endl;
        }else {
            cout << "NO" << endl;
        }
    }
}