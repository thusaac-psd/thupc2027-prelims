#include <bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 1e5 + 5;
struct node {
	int x, y, id;
	friend bool operator<(node x, node y) {
		return (x.x != y.x ? x.x < y.x : x.y < y.y);
	}
	friend node operator-(node x, node y) {
		return {x.x - y.x, x.y - y.y, 0};
	}
	friend bool operator==(node x, node y) {
		return x.x == y.x && x.y == y.y && x.id == y.id;
	}
    friend bool operator!=(node x, node y) {
		return !(x == y);
	}
} x[3], y[3];
node cp(node x, node y, node z) {
	node d; d.id = x.id;
	d.x = z.x - (x.x - y.x), d.y = z.y - (x.y - y.y);
	return d;
}
int dis(node x, node y) {
	return (x.x - y.x) * (x.x - y.x) + (x.y - y.y) * (x.y - y.y);
}
pair<int, pair<int, int> > chk(node x, node y, node z) {
	int k = y.x * x.y - x.x * y.y, b = z.x * x.y - x.x * z.y;
	if(b % k != 0)
		return make_pair(0, make_pair(0, 0));
	int k2 = b / k;
	b = z.x - k2 * y.x, k = x.x;
	if(!k) {
		b = z.y - k2 * y.y, k = x.y;
	}
//	cout << k << " " << b << endl;
//	cout << x.x << " " << x.y << " " << y.x << " " << y.y << " " << z.x << " " << z.y << endl;
	if(b % k != 0)
		return make_pair(0, make_pair(0, 0));
	int k1 = b / k;
	return make_pair(1, make_pair(k1, k2));
}
bool chk(node x[], node y[]) {
	for (int i = 0; i <= 2; i++)
		for (int j = i + 1; j <= 2; j++)
			if(x[j] - x[i] != y[j] - y[i])
				return 0;
	node x1 = {x[0].x - x[1].x, x[0].y - x[1].y};
	node x2 = {x[0].x - x[2].x, x[0].y - x[2].y};
	node x3 = {x[0].x - y[0].x, x[0].y - y[0].y};
	pair<int, pair<int, int> > p = chk(x1, x2, x3);
	if(!p.first)
		return 0;
	int k1 = p.second.first, k2 = p.second.second;
//	cout << x[0].x << " " << x[0].y << " " << x[1].x << " " << x[1].y << endl;
//	cout << k1 << " " << k2 << endl;
	int coef = (x[1].id - x[0].id) * k1 + (x[2].id - x[0].id) * k2; coef = (coef % 3 + 3) % 3;
	for (int i = 0; i <= 2; i++)
		if((x[i].id + coef) % 3 != y[i].id)
			return 0;
	return 1;
}
node yt[3];
void solve() {
	for (int i = 0; i <= 2; i++)
		cin >> x[i].x >> x[i].y, x[i].id = i;
	for (int i = 0; i <= 2; i++)
		cin >> y[i].x >> y[i].y, y[i].id = i;
	for (int i = 0; i <= 2; i++)
		yt[i] = y[i];
	do {
		if(chk(x, yt)) {
			cout << "YES" << endl;
			return ;
		}
	} while(next_permutation(yt + 0, yt + 3));
	y[0] = cp(y[0], y[1], y[2]);
	for (int i = 0; i <= 2; i++)
		yt[i] = y[i];
	do {
		if(chk(x, yt)) {
			cout << "YES" << endl;
			return ;
		}
	} while(next_permutation(yt + 0, yt + 3));
	cout << "NO" << endl;
}
signed main() {
	int T; cin >> T;
	while(T--)
		solve();
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/