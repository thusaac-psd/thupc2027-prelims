#include<bits/stdc++.h>
using namespace std;
#define int long long
int x1, yy1, x2, y2, x3, y3, inf = 1e18;
pair<int, int>wj = {-inf, -inf};
pair<int, int>cal(int a, int b) {
    int xl1 = x2 - x1, xl2 = y2 - yy1;
    int ux1, vy1;
    if(xl1 == 0) {
        if((b - yy1) % xl2 != 0) return wj;
        ux1 = (b - yy1) / xl2;
    }
    else if(xl2 == 0) {
        if((a - x1) % xl1 != 0) return wj;
        ux1 = (a - x1) / xl1;
    }
    else {
        if((a - x1) % xl1 != 0) return wj;
        if((b - yy1) % xl2 != 0) return wj;
        ux1 = (a - x1) / xl1;
        if(xl2 * ux1 != b - yy1) return wj;
    }


    xl1 = x3 - x1; xl2 = y3 - yy1;
    if(xl1 == 0) {
        if((b - yy1) % xl2 != 0) return wj;
        vy1 = (b - yy1) / xl2;
    }
    else if(xl2 == 0) {
        if((a - x1) % xl1 != 0) return wj;
        vy1 = (a - x1) / xl1;
    }
    else {
        if((a - x1) % xl1 != 0) return wj;
        if((b - yy1) % xl2 != 0) return wj;
        vy1 = (a - x1) / xl1;
        if(xl2 * vy1 != b - yy1) return wj;
    } 

    return {vy1, ux1};

    // if((a - x1) % (x2 - x1) != 0) return {-inf, -inf};
    // if((b - yy1) % (y2 - yy1) != 0) return {-inf, -inf};
    // int ux1 = (a - x1) / (x2 - x1), vy1 = (b - yy1) / (y2 - yy1);
    // return {ux1, vy1};
}
int getval(pair<int, int>p) {
    int lx1 = (p.first % 3 + 3) % 3, lx2 = (p.second % 3 + 3) % 3;
    if(lx2 == 0) {
        if(lx1 == 0) return 1;
        if(lx1 == 1) return 3;
        if(lx1 == 2) return 2;
    }
    if(lx2 == 1) {
        if(lx1 == 0) return 2;
        if(lx1 == 1) return 1;
        if(lx1 == 2) return 3;
    }
    if(lx2 == 2) {
        if(lx1 == 0) return 3;
        if(lx1 == 1) return 2;
        if(lx1 == 2) return 1;
    }
}
signed main() {
    int t; scanf("%lld", &t);
    while(t--) {
        scanf("%lld%lld%lld%lld%lld%lld", &x1, &yy1, &x2, &y2, &x3, &y3);
        int u1, v1, u2, v2, u3, v3;
        scanf("%lld%lld%lld%lld%lld%lld", &u1, &v1, &u2, &v2, &u3, &v3);
        pair<int, int>p[5] = {{0ll, 0ll}, cal(u1, v1), cal(u2, v2), cal(u3, v3)};
        // for(int i = 1; i <= 3; i++) {
        //     printf("%lld %lld %lld\n", i, p[i].first, p[i].second);
        // }
        if(p[1] == wj || p[2] == wj || p[3] == wj) {
            printf("No\n");
            continue;
        }
        // printf("---\n");
        if(getval(p[1]) != 1 || getval(p[2]) != 2 || getval(p[3]) != 3) {
            printf("No\n");
            continue;
        }
        // printf("---\n");
        bool flag = 0;
        for(int i = 1; i <= 3; i++) {
            for(int j = 1; j <= 3; j++) {
                if(j == i) continue;
                int x = j, y = 6 - i - j;
                if(((p[i].first - 1 == p[x].first || p[i].first + 1 == p[x].first) && p[i].second == p[x].second) && (p[i].first == p[y].first && (p[i].second + 1 == p[y].second || p[i].second - 1 == p[y].second))){
                    flag = 1;
                    break;
                }
            }
            if(flag) break;
        }
        if(flag) printf("Yes\n");
        else printf("No\n");
    } 
}