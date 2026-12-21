#include<bits/stdc++.h>
#define int long long
using namespace std;
int p[10][10];
struct tt {
	int x, y;
}a[10], b[10];
bool ck(int o1, int o2, int p1, int p2) {
	if ((a[o1].x - a[o2].x) * (b[p1].y - b[p2].y) != (a[o1].y - a[o2].y) * (b[p1].x - b[p2].x)) return 0;
	if ((a[o1].x - a[o2].x) * (a[o1].x - a[o2].x) + (a[o1].y - a[o2].y) * (a[o1].y - a[o2].y) != (b[p1].x - b[p2].x) * (b[p1].x - b[p2].x) + (b[p1].y - b[p2].y) * (b[p1].y - b[p2].y)) return 0;
	return 1;
} 
bool check(int x, int y, int z) {
	if (ck(1, 2, x, y) && ck(2, 3, y, z) && ck(3, 1, z, x)) {
		return 1;
	}
	return 0;
}
bool ckk(int x, int y, int z) {
	int aa, bb, cc, dd, nn, mm;
	nn = b[x].x - a[x].x, mm = b[x].y - a[x].y;
	tt nx1, nx2, nx3;
	nx1 = {a[y].x + a[z].x - a[x].x, a[y].y + a[z].y - a[x].y};
	nx2 = {a[y].x - (a[x].x - a[y].x), a[y].y - (a[x].y - a[y].y)};
	nx3 = {a[y].x + nx2.x - nx1.x, a[y].y + nx2.y - nx1.y};
	aa = nx1.x - a[x].x, bb = nx1.y - a[x].y;
	cc = nx3.x - a[x].x, dd = nx3.y - a[x].y;
	if ((bb * nn - aa * mm) % (bb * cc - aa * dd) == 0 && (nn * dd - cc * mm) % (aa * dd - bb * cc) == 0) return 1;
	return 0;
}
void solve() {
	scanf("%lld%lld%lld%lld%lld%lld", &a[1].x, &a[1].y, &a[2].x, &a[2].y, &a[3].x, &a[3].y);
	scanf("%lld%lld%lld%lld%lld%lld", &b[1].x, &b[1].y, &b[2].x, &b[2].y, &b[3].x, &b[3].y);
	bool bl = 0;
	for (int i = 1; i <= 6; i++) {
		bl |= check(p[i][1], p[i][2], p[i][3]);
	}
	if (!bl) {
		printf("No\n");
		return ;
	}
	if (ckk(1, 2, 3) && ckk(2, 1, 3) && ckk(3, 1, 2)) {
		printf("Yes\n");
		return ;
	}
	printf("No\n");
}
signed main() {
	int T;
	cin >> T;
	p[1][1] = 1, p[1][2] = 2, p[1][3] = 3;
	p[2][1] = 1, p[2][2] = 3, p[2][3] = 2;
	p[3][1] = 2, p[3][2] = 1, p[3][3] = 3;
	p[4][1] = 2, p[4][2] = 3, p[4][3] = 1;
	p[5][1] = 3, p[5][2] = 1, p[5][3] = 2;
	p[6][1] = 3, p[6][2] = 2, p[6][3] = 1;
	while (T--) {
		solve();
	}
	return 0;
}