#include <bits/stdc++.h>
using namespace std;
#define int __int128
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
int read() {
	int sum = 0, f = 1; char c = getchar();
	while(!isdigit(c)) {
		if(c == '-')
			f = -1;
		c = getchar();
	}
	while(isdigit(c))
		sum = sum * 10 + c - '0', c = getchar();
	return sum * f;
}
bool chk(node x[], node y[]) {
	for (int i = 0; i <= 2; i++)
		for (int j = i + 1; j <= 2; j++)
			if(x[j] - x[i] != y[j] - y[i])
				return 0;
    // cout << "adsf" << endl;
	node x1 = {x[0].x - x[1].x, x[0].y - x[1].y};
	node x2 = {x[0].x - x[2].x, x[0].y - x[2].y};
	node x3 = {x[0].x - y[0].x, x[0].y - y[0].y};
	pair<int, pair<int, int> > p = chk(x1, x2, x3);
	if(!p.first)
		return 0;
	int k1 = p.second.first, k2 = p.second.second;
	// cout << x[0].x << " " << x[0].y << " " << x[1].x << " " << x[1].y << endl;
//	cout << k1 << " " << k2 << endl;
	int coef = (x[1].id - x[0].id) * k1 + (x[2].id - x[0].id) * k2; coef = (coef % 3 + 3) % 3;
	for (int i = 0; i <= 2; i++)
		if((x[i].id + coef) % 3 != y[i].id)
			return 0;
	for (int i = 0; i <= 2; i++) {
		int xx = x[i].x - x1.x * k1 - x2.x * k2;
		int yy = x[i].y - x1.y * k1 - x2.y * k2;
		if(xx != y[i].x || yy != y[i].y)
			return 0;
	}
	return 1;
}
node yt[3];
void solve() {
	for (int i = 0; i <= 2; i++)
		x[i].x = read(), x[i].y = read(), x[i].id = i;
	for (int i = 0; i <= 2; i++)
		y[i].x = read(), y[i].y = read(), y[i].id = i;
    sort(y + 0, y + 3);
	for (int i = 0; i <= 2; i++)
		yt[i] = y[i];
	do {
        // cout << "adsf" << endl;
		if(chk(x, yt)) {
			cout << "YES" << endl;
			return ;
		}
	} while(next_permutation(yt + 0, yt + 3));
	y[0] = cp(y[0], y[1], y[2]);
    sort(y + 0, y + 3);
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
	int T = read();
	while(T--)
		solve();
	return 0;
}
/*
1
0 0 1 0 0 2
1 2 2 2 1 4
*/