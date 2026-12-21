#include <bits/stdc++.h> 
using namespace std;
int T;
struct node{
	int x, y;
	friend bool operator <(node x, node y) {
		return x.x == y.x ? x.y < y.y : x.x < y.x;
	}
}p[4], q[4], e1[4], e2[4];
long long calc(node x, node y) {
	return 1ll * x.x * y.y - 1ll * x.y * y.x;
}
signed main() {
	cin >> T;
	while(T --) {
		int fl = 1;
		for(int i = 1; i < 4; i ++) cin >> p[i].x >> p[i].y;
		for(int i = 1; i < 4; i ++) cin >> q[i].x >> q[i].y;
		for(int i = 1; i < 4; i ++) {
			e1[i] = {p[i % 3 + 1].x - p[i].x, p[i % 3 + 1].y - p[i].y};
			e2[i] = {q[i % 3 + 1].x - q[i].x, q[i % 3 + 1].y - q[i].y};
		}
		sort(e1 + 1, e1 + 4);
		sort(e2 + 1, e2 + 4);
		for(int i = 1; i < 4; i ++) if(e1[i].x != e2[i].x || e1[i].y != e2[i].y) fl = 0;
		if(!fl) {
			puts("No");
			continue;
		}
		node X = {p[3].x - p[1].x, p[3].y - p[1].y};
		node Y = {p[2].x - p[1].x, p[2].y - p[1].y};
		node tot = {q[1].x - p[1].x, q[1].y - p[1].y};
		long long v1 = calc(X, Y), v2 = calc(tot, Y), v3 = calc(X, tot);
		if(v1 < 0) v1 = -v1, v2 = -v2, v3 = -v3;
		if(v2 % v1 || v3 % v1) {
			puts("No");
			continue;
		}
		if(abs(v2 / v1 - v3 / v1) % 3) {
			puts("No");
			continue;
		}
		puts("Yes");
	}
}