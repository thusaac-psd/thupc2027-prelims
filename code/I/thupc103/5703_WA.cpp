#include <bits/stdc++.h>
#define ll long long
#define inf 2147483647 //9223372036854775807
using namespace std;

inline ll rd() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') { if(ch == '-') f = -1; ch = getchar(); }
	while(ch >= '0' && ch <= '9') x = x * 10 + ch - 48, ch = getchar();
	return x * f;
}

const ll N = 2e5 + 5;
struct Node {
	ll x, y;
} p[4], q[4];

ll chk() {
	ll dx = (p[2].x - p[1].x) + (p[3].x - p[1].x);
	ll dy = (p[2].y - p[1].y) + (p[3].y - p[1].y);
	ll kx = 0, ky = 0;
	if(dx) {
		if((q[1].x - p[1].x) % dx) return 0;
		kx = (q[1].x - p[1].x) / dx;
	}
	if(dy) {
		if((q[1].y - p[1].y) % dy) return 0;
		ky = (q[1].y - p[1].y) / dy;
	}
	if((kx - ky) % 3) return 0;
	if(q[2].x != p[2].x + kx * dx) return 0;
	if(q[3].x != p[3].x + kx * dx) return 0;
	if(q[2].y != p[2].y + ky * dy) return 0;
	if(q[3].y != p[3].y + ky * dy) return 0;
	return 1;
}
ll solve() {
	for(ll i = 1; i <= 3; i++) 
		p[i].x = rd(), p[i].y = rd();
	for(ll i = 1; i <= 3; i++) 
		q[i].x = rd(), q[i].y = rd();
	if(chk()) return 1;
	p[1].x = p[2].x + p[3].x - p[1].x;
	p[1].y = p[2].y + p[3].y - p[1].y;
	if(chk()) return 1;
	return 0;
}
signed main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	for(ll _ = rd(); _--; ) puts(solve() ? "Yes" : "No");
	return 0;
}
/*

g++ .cpp -o t -std=c++14 -O2 -static -Wall

*/