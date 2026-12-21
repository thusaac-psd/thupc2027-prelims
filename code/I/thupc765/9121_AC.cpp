#include<bits/stdc++.h>
#define int long long
using namespace std;
struct Point {
    int x, y;
    Point operator+(const Point& other) const { return {x + other.x, y + other.y}; }
    Point operator-(const Point& other) const { return {x - other.x, y - other.y}; }
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};
void solve() {
    int x1,y1,x2,y2,x3,y3;
    cin>>x1>>y1>>x2>>y2>>x3>>y3;
    int u1,v1,u2,v2,u3,v3;
    cin>>u1>>v1>>u2>>v2>>u3>>v3;
    Point p1={x1,y1},p2={x2,y2},p3={x3,y3};
    Point q1={u1,v1},q2={u2,v2},q3={u3,v3};
    Point Sp=p1+p2+p3;
    Point Sq=q1+q2+q3;
    bool s_ok = 0;
    if ((Sq.x - Sp.x) % 3 == 0 && (Sq.y - Sp.y) % 3 == 0) s_ok = true;
    if ((Sq.x + Sp.x) % 3 == 0 && (Sq.y + Sp.y) % 3 == 0) s_ok = true;
    if (!s_ok) {
        cout << "No\n";
        return;
    }
	Point vec_u = p2 - p1;
    Point vec_v = p3 - p1;
    Point vec_u_prime = q2 - q1;
    Point vec_v_prime = q3 - q1;
    vector<pair<Point, Point>> orbit = {
        {vec_u, vec_v},
        {{-vec_v.x, -vec_v.y}, {-vec_u.x, -vec_u.y}},
        {{-vec_u.x + vec_v.x, -vec_u.y + vec_v.y}, vec_v},
        {vec_u, {vec_u.x - vec_v.x, vec_u.y - vec_v.y}},
        {{-vec_v.x, -vec_v.y}, {vec_u.x - vec_v.x, vec_u.y - vec_v.y}},
        {{-vec_u.x + vec_v.x, -vec_u.y + vec_v.y}, {-vec_u.x, -vec_u.y}}
    };
    bool orient_ok = 0;
    for (auto& p : orbit) {
        if (p.first == vec_u_prime && p.second == vec_v_prime) {
            orient_ok = 1;
            break;
        }
    }
    if (!orient_ok) {
        cout << "No\n";
        return;
    }
    Point diff = q1 - p1;
    int det = vec_u.x * vec_v.y - vec_u.y * vec_v.x;
    int x_num = diff.x * vec_v.y - diff.y * vec_v.x;
    int y_num = vec_u.x * diff.y - vec_u.y * diff.x;
    if (x_num % det != 0 || y_num % det != 0) {
        cout << "No\n";
        return;
    }
    int x = x_num / det;
    int y = y_num / det;
    if ((x - y) % 3 != 0) {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
}
signed main() {
    int t;
    cin>>t;while (t--) solve();
    return 0;
}