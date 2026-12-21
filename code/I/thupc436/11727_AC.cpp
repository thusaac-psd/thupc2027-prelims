#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
void solve(){
	int x1,y1,x2,y2,x3,y3; cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	int u1,v1,u2,v2,u3,v3; cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	int ax = x2 - x1,ay = y2 - y1,bx = x3 - x1,by = y3 - y1;
	int d = ax * by - ay * bx;
	int ux[3] = {u1,u2,u3},vy[3] = {v1,v2,v3};
	for(int i = 0;i < 3;i++){
		int i0 = i,i1 = (i + 1) % 3,i2 = (i + 2) % 3;
		int d1x = ux[i1] - ux[i0],d1y = vy[i1] - vy[i0];
		int d2x = ux[i2] - ux[i0],d2y = vy[i2] - vy[i0];
		bool up = (d1x == ax && d1y == ay && d2x == bx && d2y == by);
		bool dw = (d1x == -bx && d1y == -by && d2x == -ax && d2y == -ay);
		if(!up && !dw) continue;
		int rx = ux[i0] - x1,ry = vy[i0] - y1;
		int uu = rx * by - ry * bx,vv = ax * ry - ay * rx;
		if(uu % d == 0 && vv % d == 0){
			int chk = (uu / d % 3) - (vv / d % 3) - i + 6;
			if(chk % 3 == 0){
				cout << "Yes\n";
				return;
			}
		}
	}
	cout << "No\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int tid,T = 1; cin >> T;
	while(T--) solve();
	return 0;
}