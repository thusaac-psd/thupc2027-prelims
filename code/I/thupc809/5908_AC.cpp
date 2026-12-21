#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, p1x, p1y, p2x, p2y, p3x, p3y, q1x, q1y, q2x, q2y, q3x, q3y, flag;
int M[6][4] = {{1,0,0,1}, {0,-1,-1,0}, {-1,1,0,1}, {1,0,1,-1}, {-1,1,-1,0}, {0,-1,1,-1}};
signed main(){
	scanf ("%lld", &t);
	while (t --){
		scanf ("%lld%lld%lld%lld%lld%lld", &p1x, &p1y, &p2x, &p2y, &p3x, &p3y);
		scanf ("%lld%lld%lld%lld%lld%lld", &q1x, &q1y, &q2x, &q2y, &q3x, &q3y);
		int ux = p2x-p1x, uy = p2y-p1y, vx = p3x-p1x, vy = p3y-p1y;
		int sx = q2x-q1x, sy = q2y-q1y, tx = q3x-q1x, ty = q3y-q1y;
		int dx = q1x-p1x, dy = q1y-p1y;
		flag = 0;
		for (int i=0; i<6; i++){
			int x = M[i][0], y = M[i][1], z = M[i][2], w = M[i][3];
			int ssx = x*ux+y*vx, ssy = x*uy+y*vy;
			int ttx = z*ux+w*vx, tty = z*uy+w*vy;
			if (ssx == sx && ssy == sy && ttx == tx && tty == ty){
				flag = 1;
				break;
			}
		}
		if (!flag){
			puts ("No");
			continue;
		}
		int det = ux*vy-uy*vx, d1 = dx*vy-dy*vx, d2 = ux*dy-uy*dx;
		if (det == 0 || d1%det || d2%det){
			puts ("No");
			continue;
		}
		int tmp1 = d1/det, tmp2 = d2/det;
		int mo1 = tmp1%3, mo2 = tmp2%3;
		if (mo1<0) mo1 += 3;
		if (mo2<0) mo2 += 3;
		if (mo1 == mo2) puts ("Yes");
		else puts ("No");
	}
	return 0;
}
