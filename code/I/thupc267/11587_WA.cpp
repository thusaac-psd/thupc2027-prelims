#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int MOD = 998244353;
int T;
struct node{
    long long x, y;
}p[10], q[10], vec1[10], vec2[10];
ll delta_x(node a, node b) {
    return a.x - b.x;
}
ll delta_y(node a, node b) {
    return a.y - b.y;
}
ll check(int i){
    // cout << "ID = " << i << "\n\n\n\n\n";
    ll dx1 = delta_x(p[i], p[(i+1)%3]);
    ll dy1 = delta_y(p[i], p[(i+1)%3]);
    ll dx2 = p[(i+1)%3].x + p[(i+2)%3].x - 2*p[i].x;
    ll dy2 = p[(i+1)%3].y + p[(i+2)%3].y - 2*p[i].y;
    // cout << "testing" << dx1 << "\n\n\n";
    // cout << ((q[i].x - p[i].x)*dy2 - (q[i].y - p[i].y)*dx2) << "\n\n\n\n";
    // cout << "Able " << (3*(dx1*dy2-dx2*dy1)) << "\n\n\n";
    if ((((q[i].x - p[i].x)*dy2 - (q[i].y - p[i].y)*dx2)%(3*(dx1*dy2-dx2 *dy1)))!=0) {
        // cout << "debuging\n\n\n\n";
        return 1;
    }
    // cout << "debuging\n\n\n\n";
    ll k1 = ((q[i].x - p[i].x)*dy2 - (q[i].y - p[i].y)*dx2)/(3*(dx1*dy2-dx2*dy1));
    return dx2 != 0 ? (q[i].x - p[i].x - 3*dx1*k1)%dx2 : (q[i].y - p[i].y - 3*dy1*k1)%dy2;
}
bool cmp(node a, node b) {
    return a.x == b.x ? a.y < b.y : a.x < b.x;
}
signed main() {
    cin >> T;
    while(T--) {
        for (int i = 0; i < 3; i++) {
            cin >> p[i].x >> p[i].y;
        }
        for (int i = 0; i < 3; i++) {
            cin >> q[i].x >> q[i].y;
        }
        if (!(check(0)||check(1)||check(2))) {
            vec1[1] = {p[0].x - p[1].x, p[0].y - p[1].y};
            vec1[2] = {p[1].x - p[2].x, p[1].y - p[2].y};
            vec1[3] = {p[2].x - p[0].x, p[2].y - p[0].y};
            vec2[1] = {q[0].x - q[1].x, q[0].y - q[1].y};
            vec2[2] = {q[1].x - q[2].x, q[1].y - q[2].y};
            vec2[3] = {q[2].x - q[0].x, q[2].y - q[0].y};
            sort(vec1 + 1, vec1 + 4, cmp);
            sort(vec2 + 1, vec2 + 4, cmp);
            if ((vec1[1].x == vec2[1].x && vec1[1].y == vec2[1].y)&&(vec1[2].x == vec2[2].x && vec1[2].y == vec2[2].y)&&(vec1[3].x == vec2[3].x && vec1[3].y == vec2[3].y)) {
                cout << "Yes\n";
            } else {
                cout << "No\n";
            }
            // ll l[10], r[10];
            // ll dx12 = delta_x(p[0], p[1]), dx13 = delta_x(p[0], p[2]), dx23 = delta_x(p[1], p[2]);
            // ll dy12 = delta_y(p[0], p[1]), dy13 = delta_y(p[0], p[2]), dy23 = delta_y(p[1], p[2]);
            // l[1] = dx12 * dx12 + dy12 * dy12;
            // l[2] = dx13 * dx13 + dy13 * dy13;
            // l[3] = dx23 * dx23 + dy23 * dy23;
            // dx12 = delta_x(q[0], q[1]), dx13 = delta_x(q[0], q[2]), dx23 = delta_x(q[1], q[2]);
            // dy12 = delta_y(q[0], q[1]), dy13 = delta_y(q[0], q[2]), dy23 = delta_y(q[1], q[2]);
            // r[1] = dx12 * dx12 + dy12 * dy12;
            // r[2] = dx13 * dx13 + dy13 * dy13;
            // r[3] = dx23 * dx23 + dy23 * dy23;
            // // cout <<"Testing!!!!\n\n\n\n";
            // sort(l + 1, l + 4), sort(r + 1, r + 4);
            // if(l[1] == r[1] && l[2] == r[2] && l[3] == r[3]) {
            //     cout << "Yes\n";
            // } else {
            //     cout << "No\n";
            // }
        }else {
            cout << "No\n";
        }
    }
    return 0;
}
/*
1
1000000000 1000000000 -1000000000 -1000000000 1 1
-1000000000 -1000000000 1000000000 1000000000 1 1

*/