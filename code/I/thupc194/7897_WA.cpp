#include <bits/stdc++.h>
using namespace std;

typedef __int128  ll;

int n;

int tot;
int state[100100][5][5];
int tmp[5][5];

inline bool chk(int x) {
//	for (int i = 1; i <= 3; i++) {
//		for (int j = 1; j <= 3; j++) {
//			for (int k = 1; k <= 3; k++) {
//				if (tmp[i][k] - tmp[j][k] != state[x][i][k] - state[x][j][k]) {
//					return 0;
//				}
//			}
//		}
//	}
	for (int j = 1; j <= 3; j++) {
		for (int k = 1; k <= 3; k++) {
			if (tmp[j][k] != state[x][j][k]) {
				return 0;
			}
		}
	}
	return 1;
}

inline bool chk2(int x) {
	for (int i = 1; i <= 3; i++) {
		for (int j = 1; j <= 3; j++) {
			for (int k = 1; k <= 3; k++) {
				if (tmp[i][k] - tmp[j][k] != state[x][i][k] - state[x][j][k]) {
					return 0;
				}
			}
		}
	}
	return 1;
}

int tt;
int idx[10]; 

int T, ans;
__int128 sx[10];
__int128 sy[10];
__int128 tx[10];
__int128 ty[10];

__int128 sumx[10];
__int128 sumy[10];

int main() {
	tot = 1;
	for (int i = 1; i <= 3; i++) {
		state[1][i][i] = 1;
		tmp[i][i] = 1;
	}
	for (int i = 1; i <= tot; i++) {
		for (int j = 1; j <= 3; j++) {
			for (int k = 1; k <= 3; k++) {
				for (int l = 1; l <= 3; l++) {
					tmp[k][l] = state[i][k][l];
				}
			}
			for (int k = 1; k <= 3; k++) {
				tmp[j][k] = state[i][1][k] + state[i][2][k] + state[i][3][k] - 2 * state[i][j][k];
			}
			bool flag = 0;
			for (int k = 1; k <= tot; k++) {
				if (chk(k)) {
					flag = 1;
					break;
				}
			}
			if (!flag) {
				tot++;
				for (int k = 1; k <= 3; k++) {
					for (int l = 1; l <= 3; l++) {
						state[tot][k][l] = tmp[k][l];
					}
				}
				if (tot > 1000) {
					break; 
				}
			}
		}
		if (tot > 1000) {
			break;
		}
	}
	for (int i = 1; i <= 1000; i++) {
		bool flag = 0;
		for (int j = 1; j <= 3; j++) {
			for (int k = 1; k <= 3; k++) {
				tmp[j][k] = state[i][j][k];
			}
		}
		for (int j = 1; j < i; j++) {
			if (chk2(j)) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			continue;
		}
		idx[++tt] = i;
//		for (int j = i + 1; j <= 1000; j++) {
//			if (chk2(j)) {
//				for (int k = 1; k <= 3; k++) {
//					for (int l = 1; l <= 3; l++) {
//						cout << state[i][k][l] - state[j][k][l] << " ";
//					}
//					cout << endl;
//				}
//				cout << endl;
//				break; 
//			}
//		}
//		exit(1);
	}
	scanf("%d", &T);
	while (T--) {
		ans = 0;
		for (int i = 1; i <= 3; i++) {
			long long x;
			scanf("%lld", &x);
			sx[i] = x;
			scanf("%lld", &x);
			sy[i] = x;
		}
		for (int i = 1; i <= 3; i++) {
			long long x;
			scanf("%lld", &x);
			tx[i] = x;
			scanf("%lld", &x);
			ty[i] = x;
		}
		for (int i = 1; i <= 6; i++) {
			int o = idx[i];
			bool flag = 1;
			for (int j = 1; j <= 3; j++) {
				sumx[j] = 0;
				sumy[j] = 0;
				for (int k = 1; k <= 3; k++) {
					sumx[j] += sx[k] * state[o][j][k];
					sumy[j] += sy[k] * state[o][j][k];
				}
			}
			for (int j = 1; j <= 3; j++) {
				for (int k = 1; k <= 3; k++) {
					if (sumx[j] - sumx[k] != tx[j] - tx[k]) {
						flag = 0;
					}
				}
			}
			if (!flag) {
				continue;
			}
//			for (int j = 1; j <= 3; j++) {
//				cout << sumx[j] << " " << sumy[j] << endl;
//			} 
			if (tx[1] - sumx[1] != tx[2] - sumx[2]) {
				continue;
			}
			if (tx[1] - sumx[1] != tx[3] - sumx[3]) {
				continue;
			}
			
			if (ty[1] - sumy[1] != ty[2] - sumy[2]) {
				continue;
			}
			if (ty[1] - sumy[1] != ty[3] - sumy[3]) {
				continue;
			}
			
			__int128 tox = tx[1] - sumx[1];
			__int128 sX = sx[1] + sx[2] - 2 * sx[3];
			__int128 sY = sx[1] - 2 * sx[2] + sx[3];
			
			__int128 toy = ty[1] - sumy[1];
			__int128 tX = sy[1] + sy[2] - 2 * sy[3];
			__int128 tY = sy[1] - 2 * sy[2] + sy[3];
			
			if (sY && tY) {
				swap(sX, sY);
				swap(tX, tY);
			}
			
			if (!sX || !tX) {
				ll g1 = __gcd(sX, sY);
				ll g2 = __gcd(tX, tY);
				if (g1 < 0) {
					g1 = -g1;
				}
				if (g2 < 0) {
					g2 = -g2;
				}
				if (!g1 && tox || !g2 && toy) {
					continue;
				}
				if (tox && tox % g1 || toy && toy % g2) {
					continue;
				}
				ans = 1;
				break;
			} 
			
			ll g1 = tX;
			ll g2 = sX;
			sX *= g1;
			sY *= g1;
			tox *= g1;
			
			tX *= g2;
			tY *= g2;
			toy *= g2;
			
			tY -= sY;
			toy -= tox;
			
			if (!tY && toy) {
				continue;
			}
			
			if (toy < 0) {
				toy = -toy;
			}
			
			if (tY < 0) {
				tY = -tY;
			}
			
			if (toy && toy % tY) {
				continue;
			}
			
			sX /= g1;
			sY /= g1;
			tox /= g1;
			if (tY) {
				ll Y = toy / tY;
				tox -= sY * Y;
				if (!sX && tox) {
					continue;
				}
				
				if (tox < 0) {
					tox = -tox;
				}
				
				if (sX < 0) {
					sX = -sX;
				}
				
				if (tox && tox % sX) {
					continue;
				}
				ans = 1;
				break;
			} else {
				ll g = __gcd(sX, sY);
				if (!g && tox) {
					continue;
				}
				
				if (tox < 0) {
					tox = -tox;
				}
				
				if (g < 0) {
					g = -g;
				}
				
				if (tox && tox % g) {
					continue;
				}
				ans = 1;
				break;
			}
		}
		if (ans) {
			printf("Yes\n");
		} else {
			printf("No\n");
		}
	}
	return 0;
}
