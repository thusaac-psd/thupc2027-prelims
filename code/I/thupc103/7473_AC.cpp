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
	Node(const ll &_x = 0, const ll &_y = 0) { x = _x, y = _y; }
} p[4], q[4], P[4];

ll det(Node x, Node y) { return x.x * y.y - y.x * x.y; }
ll dist(Node x) { return x.x * x.x + x.y * x.y; }
Node operator + (Node x, Node y) { return Node(x.x + y.x, x.y + y.y); }
Node operator - (Node x, Node y) { return Node(x.x - y.x, x.y - y.y); }
Node operator * (Node x, ll k) { return Node(x.x * k, x.y * k); }
bool operator == (Node x, Node y) { return x.x == y.x && x.y == y.y; }
bool operator != (Node x, Node y) { return x.x != y.x || x.y != y.y; }
ll chk() {
	Node x = Node{p[2].x - p[1].x, p[2].y - p[1].y};
	Node y = Node{p[3].x - p[1].x, p[3].y - p[1].y};
	// cout << x.x << ' ' << x.y << '\n';
	// cout << y.x << ' ' << y.y << '\n';
	for(ll i = 1; i <= 3; i++) {
		// cout << '#' << i << '\n';
		P[i].x = 0, P[i].y = 0;
		// ll tx = det(x, q[i] - p[i]), dx = dist(x);
		// cout << tx << ' ' << dx << '\n';
		// if(dx) {
		// 	if(tx * tx % dx) return 0;
		// 	P[i].y = sqrt(tx * tx / dx);
		// 	if(tx < 0) P[i].y *= -1;
		// 	if(P[i].y)
		// }
		// ll ty = det(q[i] - p[i], y), dy = dist(y);
		// if(dy) {
		// 	if(ty * ty % dy) return 0;
		// 	P[i].x = sqrt(ty * ty / dy);
		// 	if(ty < 0) P[i].x *= -1;
		// }
		Node t = q[i] - p[i];
		ll tx = t.x * y.y - t.y * y.x, dx = (x.x * y.y - x.y * y.x);
		if(dx) {
			if(tx % dx) return 0;
			P[i].x = tx / dx;
		} else if(tx != 0) return 0;
		ll ty = t.x * x.y - t.y * x.x, dy = (y.x * x.y - y.y * x.x);
		if(dy) {
			if(ty % dy) return 0;
			P[i].y = ty / dy;
		} else if(ty != 0) return 0;
		
		if(p[i] + x * P[i].x + y * P[i].y != q[i]) return 0;
		if((P[i].x - P[i].y) % 3) return 0;
	}
	P[2].x++, P[3].y++;
	// for(ll i = 1; i <= 3; i++) 
	// 	cout << '#' << P[i].x << ' ' << P[i].y << '\n';
	for(ll i = 1; i <= 3; i++) {
		ll j = i % 3 + 1, k = j % 3 + 1;
		if(P[j] - P[i] == Node(1, 0) && P[k] - P[i] == Node(0, 1)) return 1;
		if(P[k] - P[i] == Node(1, 0) && P[j] - P[i] == Node(0, 1)) return 1;
	}
	return 0;
}
ll solve() {
	for(ll i = 1; i <= 3; i++) 
		p[i].x = rd(), p[i].y = rd();
	for(ll i = 1; i <= 3; i++) 
		q[i].x = rd(), q[i].y = rd();
	if(chk()) return 1;
	p[1].x = p[2].x + p[3].x - p[1].x;
	p[1].y = p[2].y + p[3].y - p[1].y;
	// cout << p[1].x << ' ' << p[1].y << '\n';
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