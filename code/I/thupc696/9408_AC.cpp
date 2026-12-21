#include <bits/stdc++.h>
using namespace std;
long long n, m, i, j, k;
__int128 u, v, w, ax, ay, bx, by, cx, cy, dx, dy, ex, ey, fx, fy;
void read(__int128 &x){
	int k;
	scanf("%d", &k);
	x = k;
}
#define xzxt (bx==ex-dx && by==ey-dy && cx==fx-dx && cy==fy-dy)
void work(){
	read(ax), read(ay), read(bx), read(by), read(cx), read(cy);
	read(dx), read(dy), read(ex), read(ey), read(fx), read(fy);
	bx -= ax, cx -= ax, dx -= ax, ex -= ax, fx -= ax;
	by -= ay, cy -= ay, dy -= ay, ey -= ay, fy -= ay;
	ax = ay = 0;
	for(i=1; i<=6; i++){
		if(xzxt) break;
		if(i%3 == 0) dx = ex+fx-dx, dy = ey+fy-dy;
		if(i%3 == 1) ex = dx+fx-ex, ey = dy+fy-ey;
		if(i%3 == 2) fx = dx+ex-fx, fy = dy+ey-fy;
	}
	if(i > 6){
		puts("No");
		return;
	}
	w = 1ll*bx*cy-1ll*by*cx;
	if((1ll*dx*cy-1ll*dy*cx)%w || (1ll*bx*dy-1ll*by*dx)%w){
		puts("No");
		return;
	}
	u = (1ll*dx*cy-1ll*dy*cx)/w, v = (1ll*bx*dy-1ll*by*dx)/w;
	u %= 3, v %= 3;
	puts((u-v)%3==0?"Yes":"No");
}
int main(){
	int T;
	scanf("%d", &T);
	while(T--) work();
	return 0; 
}