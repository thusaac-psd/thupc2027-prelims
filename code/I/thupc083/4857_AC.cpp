#include <bits/stdc++.h>
#define int long long
using namespace std;

#define FOR(x, y, z) for(int (x) = (y); (x) <= (z); (x)++)
#define ROF(x, y, z) for(int (x) = (y); (x) >= (z); (x)--)
#define pb push_back
#define mp make_pair

struct point{int x, y;}p[100], q[100];

int cross(int x1, int y__1, int x2, int y__2){
	return x1 * y__2 - y__1 * x2;
}

void solve(){
	FOR(i, 0, 2) cin >> p[i].x >> p[i].y;
	FOR(i, 0, 2) cin >> q[i].x >> q[i].y;
	int x2 = p[1].x - p[0].x;
	int y2 = p[1].y - p[0].y;
	int x3 = p[2].x - p[0].x;
	int y3 = p[2].y - p[0].y;
	int NOW = cross(x2, y2, x3, y3);

	int a[3][3];
	FOR(i, 0, 2){
		int x = q[i].x - p[0].x;
		int y = q[i].y - p[0].y;
		int b = cross(x, y, x3, y3);
		int c = cross(x2, y2, x, y);
		if(b % NOW || c % NOW){
			cout << "No\n";
			return ;
		}
		b /= NOW, c /= NOW;
		a[i][0] = 1 - b - c;
		a[i][1] = b;
		a[i][2] = c;
	}

	// 可能的
	int P[6][3][3] = {
		{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}},
		{{-1, 1, 1}, {0, 1, 0}, {0, 0, 1}},
		{{1, 0, 0}, {1, -1, 1}, {0, 0, 1}},
		{{1, 0, 0}, {0, 1, 0}, {1, 1, -1}},
		{{-1, 1, 1}, {-1, 0, 2}, {0, 0, 1}},
		{{-1, 1, 1}, {0, 1, 0}, {-1, 2, 0}}
	};

	bool ok = 0;
	FOR(k, 0, 5){
		int flg = 1;
		FOR(i, 0, 2) FOR(j, 0, 2)
			if(a[i][j] - P[k][i][j] != a[0][j] - P[k][0][j])
				flg = 0;
		if(!flg) continue;
		if(a[0][0] - P[k][0][0] + a[0][1] - P[k][0][1] + a[0][2] - P[k][0][2] != 0) continue;
		if((a[0][0] - P[k][0][0] - a[0][1] + P[k][0][1]) % 3 != 0) continue;
		if((a[0][0] - P[k][0][0] - a[0][2] + P[k][0][2]) % 3 != 0) continue;
		cout << "Yes\n";
		ok = 1;
		break;
	}

	if(!ok) cout << "No\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);

	int T; cin >> T;
	while(T--){
		solve();
	}
	return 0;
}