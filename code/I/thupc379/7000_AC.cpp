#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef __int128 ll;
int fx[10][10],fy[10][10],sx[3],sy[3],ex[3],ey[3];
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int t;
	cin >> t;
	while(t--){
		for(int i = 0; i < 3; i++) cin >> sx[i] >> sy[i];
		for(int i = 0; i < 3; i++) cin >> ex[i] >> ey[i];
		ll a = sx[1] - sx[0],b = sy[1] - sy[0],c = sx[2] - sx[0],d = sy[2] - sy[0];
		ll tx1 = a - 2 * c,ty1 = b - 2 * d,tx2 = c - 2 * a,ty2 = d - 2 * b;
		for(int i = 0; i < 3; i++){
			fx[0][i] = sx[i];
			fy[0][i] = sy[i];
		}
		fx[1][0] = sx[1] + sx[2] - sx[0];
		fy[1][0] = sy[1] + sy[2] - sy[0];
		fx[1][1] = sx[1];
		fy[1][1] = sy[1];
		fx[1][2] = sx[2];
		fy[1][2] = sy[2];
		fx[2][0] = sx[0];
		fy[2][0] = sy[0];
		fx[2][1] = sx[0] + sx[2] - sx[1];
		fy[2][1] = sy[0] + sy[2] - sy[1];
		fx[2][2] = sx[2];
		fy[2][2] = sy[2];
		fx[3][0] = sx[0];
		fy[3][0] = sy[0];
		fx[3][1] = sx[1];
		fy[3][1] = sy[1];
		fx[3][2] = sx[0] - sx[2] + sx[1];
		fy[3][2] = sy[0] - sy[2] + sy[1];
		fx[4][0] = 2 * sx[2] - sx[1];
		fy[4][0] = 2 * sy[2] - sy[1];
		fx[4][1] = sx[0] + sx[2] - sx[1];
		fy[4][1] = sy[2] + sy[0] - sy[1];
		fx[4][2] = sx[2];
		fy[4][2] = sy[2];
		fx[5][0] = 2 * sx[1] - sx[2];
		fy[5][0] = 2 * sy[1] - sy[2];
		fx[5][1] = sx[1];
		fy[5][1] = sy[1];
		fx[5][2] = sx[0] + sx[1] - sx[2];
		fy[5][2] = sy[0] + sy[1] - sy[2];
		bool ok = false;
		ll chaji = (ll)tx1 * ty2 - (ll)ty1 * tx2;
		for(int i = 0; i < 6; i++){
			ll exx = ex[0] - fx[i][0];
			ll eyy = ey[0] - fy[i][0];
			if((ex[1] - fx[i][1] != exx) || (ey[1] - fy[i][1] != eyy) || (ex[2] - fx[i][2] != exx) || (ey[2] - fy[i][2] != eyy)) continue;
			ll lastn = (ll)exx * ty2 - (ll)eyy * tx2,lastm = (ll)eyy * tx1 - (ll)exx * ty1;
			if(lastn % chaji == 0 && lastm % chaji == 0){
				ok = true;
				break;
			}
		}
		if(ok) cout << "Yes" << '\n';
		else cout << "No" << '\n';
	}
	return 0;
}