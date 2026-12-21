#include <iostream>
#define int long long 
using namespace std;
int T;
struct point{
	int x, y;
}p[5], q[5], n11, n21, n12;//n i 做 j 
int check(){
	for (int i = 1; i <= 3; ++i){
		if (p[i].x != q[i].x){
			return 0; 
		}
		if (p[i].y != q[i].y){
			return 0; 
		}
	}
	return 1;
}
void solve(){
	cin >> p[1].x >> p[1].y >> p[2].x >> p[2].y >> p[3].x >> p[3].y;
	cin >> q[1].x >> q[1].y >> q[2].x >> q[2].y >> q[3].x >> q[3].y;
	n11 = {p[2].x + p[3].x - p[1].x, p[2].y + p[3].y - p[1].y};
	n21 = {n11.x + p[3].x - p[2].x, n11.y + p[3].y - p[2].y};
	n12 = {n21.x + p[3].x - n11.x, n21.y + p[3].y - n11.y};
	int x1 = p[1].x, y1 = p[1].y;
	int x2 = p[1].x - n11.x, y2 = p[1].y - n11.y;
	int x3 = p[1].x - n12.x, y3 = p[1].y - n12.y;
	int x4 = q[1].x, y4 = q[1].y;
	int fz1 = y3 * (x4 - x1) - x3 * (y4 - y1);
	int fz2 = y2 * (x4 - x1) - x2 * (y4 - y1);
	if (fz1 % (x2 * y3 - y2 * x3) != 0){
		cout << "No\n";
		return;
	}
	if (fz2 % (x2 * y3 - y2 * x3) != 0){
		cout << "No\n";
		return;
	}
	p[2].x -= p[1].x - q[1].x;
	p[2].y -= p[1].y - q[1].y;
	p[3].x -= p[1].x - q[1].x;
	p[3].y -= p[1].y - q[1].y;
	p[1].x -= p[1].x - q[1].x;
	p[1].y -= p[1].y - q[1].y;
	for (int i = 1; i <= 6; ++i){
		if (check()){
			cout << "Yes\n";
			return;
		}
		if (i % 2 == 0){
			p[2].x = p[1].x + p[3].x - p[2].x;
			p[2].y = p[1].y + p[3].y - p[2].y;
		}
		if (i % 2 == 1){
			p[3].x = p[1].x + p[2].x - p[3].x;
			p[3].y = p[1].y + p[2].y - p[3].y;
		}
	}
	cout << "No\n";
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
}

