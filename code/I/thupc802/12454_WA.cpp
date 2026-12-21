#include <bits/stdc++.h>//看我速通计算几何;
using namespace std;
const signed zhuan[6][4] = {{1, 0, 0, 1}, {0, - 1, - 1, 0}, {- 1, 1, 0, 1}, {1, 0, 1, - 1}, {- 1, 1, - 1, 0}, {0, - 1, 1, - 1}};
#define int __int128
struct hhh{
	int x, y;
}p[5], q[5];
int cha(const hhh & a, const hhh & b){//a cha b = a. x * b. y - a. y * b. x;
	return(int)a. x * b. y - (int)a. y * b. x;
}
bool Zhuan(const hhh q, hhh pp, hhh a, hhh b, int h, int & u, int & v){
	hhh d = {q. x - pp. x, q. y - pp. y};
	int asa = cha(d, b);
	int asb = cha(a, d);
	if(asa % h || asb % h){
		return 0;
	}
	u = asa / h;
	v = asb / h;
	return 1;
}
inline bool check(int xa, int ya, int xb, int yb){
	for(int i = 0; i < 6; i ++){
		if(xa == zhuan[i][0] && ya == zhuan[i][1] && xb == zhuan[i][2] && yb == zhuan[i][3]){
			return 1;
		}
	}
	return 0;
}
signed t, xx, yy;
int s[11][11];
signed main(){
	ios :: sync_with_stdio(0), cin. tie(0), cout. tie(0);
	cin >> t;
	while(t --){
		for(int i = 0; i < 3; i ++){
			cin >> xx >> yy;
			p[i] = {xx, yy};
		}
		for(int i = 0; i < 3; i ++){
			cin >> xx >> yy;
			q[i] = {xx, yy};
		}
		hhh a = {p[1]. x - p[0]. x, p[1]. y - p[0]. y}, b = {p[2]. x - p[0]. x, p[2]. y - p[0]. y};
		int h = cha(a, b);
		bool ok = 1;
		for(int i = 0; i < 3; i ++){
			if(! Zhuan(q[i], p[0], a, b, h, s[i][0], s[i][1])){
				ok = 0;
				break;
			}
		}
		if(! ok){
			cout << "No\n";
			continue;
		}
		int xa = s[1][0] - s[0][0], ya = s[1][1] - s[0][1];
		int xb = s[2][0] - s[0][0], yb = s[2][1] - s[0][1];
		if(! check(xa, ya, xb, yb)){
			cout << "No\n";
			continue;
		}
		int as = (s[1][0] - s[1][1] + 3) % 3;
		if(as){//我靠了对不对啊;
			cout << "No\n";
		}
		else cout << "Yes\n";
	}
	return 0;
}