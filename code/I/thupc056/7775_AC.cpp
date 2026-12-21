// Think TWICE, code ONCE
#include <bits/stdc++.h>
#define ll __int128
using namespace std;
inline ll Read() {
    int sig = 1; ll num = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) num = (num << 3) + (num << 1) + (c ^ 48), c = getchar();
    return num * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar((x % 10) ^ 48);
}
inline ll abs(ll x) { return x > 0 ? x : -x; }
ll x[3], y[3], u[3], v[3];
typedef pair<ll, ll> Vec;
void Flip(ll *x, ll *y, int id) {
    x[id] = x[0] + x[1] + x[2] - x[id] * 2;
    y[id] = y[0] + y[1] + y[2] - y[id] * 2;
}
bool Check() {
    int i, j;
    for(i = 0; i < 3; i++) for(j = 0; j < i; j++) {
        if(x[i] - x[j] != u[i] - u[j]) return false;
        if(y[i] - y[j] != v[i] - v[j]) return false;
    }
    ll b[2][3], p, q;
    b[0][0] = x[1] - x[0], b[0][1] = x[2] - x[0], b[0][2] = u[0] - x[0];
    b[1][0] = y[1] - y[0], b[1][1] = y[2] - y[0], b[1][2] = v[0] - y[0];
    if(!b[1][0]) for(i = 0; i < 3; i++) swap(b[0][i], b[1][i]);
    ll t = b[0][0]; b[0][0] *= b[1][0], b[0][1] *= b[1][0], b[0][2] *= b[1][0];
    b[0][0] -= t * b[1][0], b[0][1] -= t * b[1][1], b[0][2] -= t * b[1][2];
    if(abs(b[0][2]) % abs(b[0][1])) return false;
    q = b[0][2] / b[0][1];
    if(abs(b[1][2] - b[1][1] * q) % abs(b[1][0])) return false;
    p = (b[1][2] - b[1][1] * q) / b[1][0];
    return abs(q - p) % 3 == 0;
}
void Solve() {
    int i;
    for(i = 0; i < 3; i++) x[i] = Read(), y[i] = Read();
    for(i = 0; i < 3; i++) u[i] = Read(), v[i] = Read();
    for(i = 0; i < 6; i++) if(Check()) { printf("Yes\n"); return ; }
    else Flip(x, y, i & 1); 
    printf("No\n");
}
int main() {
    int T = Read();
    while(T--) Solve();
}