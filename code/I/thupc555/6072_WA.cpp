#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
    int x, y;
}a[10], b[10];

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

int dis(node a, node b) {
    int lnx = a.x - b.x, lny = a.y - b.y;
    return lnx * lnx + lny * lny;
}

bool mov(node a, node b, node c) {
    int ca = a * c, cb = c * b, ab = a * b;
    if(cb % ab || ca % ab) return 0;
    int num = cb / ab + ca / ab;
    return num % 2 == 0;
} 

bool pd() {
    for(int i = 1; i <= 6; i++) b[i] = a[i];
    for(int i = 1; i <= 3; i++) b[i] = b[i] - a[1];
    int fg = 0;
    for(int j = 4; j <= 6; j++)
        b[j] = a[j] - a[4];
    for(int k = 1; k <= 3; k++) 
        if(b[k] != b[k + 3]) return 0;
    fg |= mov(b[2], b[3], a[4]);
    return fg;
}


void solve() {
    for(int i = 1; i <= 6; i++) scanf("%lld%lld", &a[i].x, &a[i].y);
    if(pd()) return puts("Yes"), void();
    a[4] = a[5] + a[6] - a[4];
    if(pd()) return puts("Yes"), void();
    puts("No");
}

signed main() {
    int t; scanf("%lld", &t);
    while(t--) solve();    
}