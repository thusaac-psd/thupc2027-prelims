#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;

int tot;
int state[100100][4][4];
int tmp[4][4];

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
ll sx[10];
ll sy[10];
ll tx[10];
ll ty[10];

ll sumx[10];
ll sumy[10];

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
			scanf("%lld%lld", &sx[i], &sy[i]);
		}
		for (int i = 1; i <= 3; i++) {
			scanf("%lld%lld", &tx[i], &ty[i]);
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
			
			ll tox = tx[1] - sumx[1];
			ll sX = sx[1] + sx[2] - 2 * sx[3];
			ll sY = sx[1] - 2 * sx[2] + sx[3];
			
			ll toy = ty[1] - sumy[1];
			ll tX = sy[1] + sy[2] - 2 * sy[3];
			ll tY = sy[1] - 2 * sy[2] + sy[3];
			
//			cout << sX << " " << sY << " " << tox << endl; 
//			cout << tX << " " << tY << " " << tot << endl; 
			
			if (sY && tY) {
				swap(sX, sY);
				swap(tX, tY);
			}
			
			if (!sX || !tX) {
				ll g1 = __gcd(sX, sY);
				ll g2 = __gcd(tX, tY);
				g1 = abs(g1);
				g2 = abs(g2);
				if (!g1 && tox || !g2 && toy) {
					continue;
				}
				if (tox % g1 || toy % g2) {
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
			
//			cout << "##" << tY << " " << toy << endl; 
			
			if (abs(toy) % abs(tY)) {
				continue;
			}
			
			ll Y = toy / tY;
			sX /= g1;
			sY /= g1;
			tox /= g1;
			tox -= sY * Y;
			if (!sX && tox) {
				continue;
			}
			
			if (abs(tox) % abs(sX)) {
				continue;
			}
			ans = 1;
//			exit(1); 
			break;
			
			// aX + bY + zZ = 
		}
		if (ans) {
			printf("Yes\n");
		} else {
			printf("No\n");
		}
	}
//	cout << tot << endl;
//	for (int i = 990; i <= 1000; i++) {
//		for (int k = 1; k <= 3; k++) {
//			for (int l = 1; l <= 3; l++) {
//				cout << state[i][k][l] << " ";
//			}
//			cout << endl;
//		}
//		cout << "--------\n";
//	} 
	return 0;
}
