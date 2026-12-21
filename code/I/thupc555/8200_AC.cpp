#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
    int x, y;
}a[10], b[10], c[10];

node operator + (node a, node b) {
    return {a.x + b.x, a.y + b.y};
}

node operator - (node a, node b) {
    return {a.x - b. x, a.y - b.y};
}

int operator * (node a, node b) {
    return a.x * b.y - a.y * b.x;
}

bool operator < (node a, node b) {
    if(a.x == b.x) return a.y < b.y;
    return a.x < b.x;
}

bool operator != (node a, node b) {
    return (a.x != b.x) || (a.y != b.y);
}

bool mov(node a, node b, node c) {
    int ca = a * c, cb  = c * b, ab = a * b;
    if(cb % ab || ca % ab) return 0;
    int x = cb / ab, y = ca / ab;
   // printf("%lld %lld %lld %lld %lld %lld\n", a.x, a.y, b.x, b.y, c.x, c.y);
   // printf("%lld %lld %lld\n", ca, cb, ab);
    //printf("%lld %lld")
    return (x - y) % 3 == 0;
} 

bool pd() {
    //puts("!!!");
    for(int i = 1; i <= 6; i++) b[i] = a[i];
    for(int i = 1; i <= 3; i++) b[i] = b[i] - a[1];
    int fg = 0;
    for(int j = 4; j <= 6; j++)
        b[j] = a[j] - a[4];
    for(int k = 1; k <= 3; k++) 
        if(b[k] != b[k + 3]) return 0;
    //printf("???"); 
    return mov(b[2], b[3], a[4] - a[1]);
}


void solve() {
    for(int i = 1; i <= 6; i++) scanf("%lld%lld", &a[i].x, &a[i].y);
    for(int i = 1; i <= 6; i++) c[i] = a[i];
    if(pd()) return puts("Yes"), void();
    a[4] = c[5] + c[6] - c[4];
    if(pd()) return puts("Yes"), void();
    a[4] = c[4];
    a[5] = c[4] + c[6] - c[5];
    //printf("%lld %lld %lld %lld %lld %lld\n", a[4].x, a[4].y, a[5].x, a[5].y, a[6].x, a[6].y);
    if(pd()) return puts("Yes"), void();
    a[5] = c[5];
    a[6] = c[4] + c[5] - c[6];
    if(pd()) return puts("Yes"), void();
    a[6] = c[6];

    for(int i = 4; i <= 6; i++) {
        node sum = a[4] + a[5] + a[6];
        a[i] = sum - a[i] - a[i];
        for(int j = 4; j <= 6; j++) {
            sum = a[4] + a[5] + a[6];
            a[j] = sum - a[j] - a[j];
           // printf("!!!%lld %lld\n", i, j);
            if(pd()) return puts("Yes"), void();
            sum = a[4] + a[5] + a[6];
            a[j] = sum - a[j] - a[j];
        }
        sum = a[4] + a[5] + a[6];
        a[i] = sum - a[i] - a[i];
    }

    puts("No");
}

signed main() {
    int t; scanf("%lld", &t);
    while(t--) solve();    
}
/*
10
0 1 0 0 1 0
0 1 1 1 1 0
0 1 0 0 1 0
2 0 1 1 1 0
0 1 0 0 1 0
2 0 3 0 2 1
0 1 0 0 1 0
2 0 1 1 2 1
*/