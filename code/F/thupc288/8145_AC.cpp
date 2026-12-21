#include <bits/stdc++.h>
using namespace std;
#define int long long
int T, n, a[200005];
vector <int> id[70][40];
int w[70][40];
int ptwo[70], pthree[40];
int rflow[70][40], uflow[70][40], sr[70][40];
int sw[70][40], tot[70];
struct opera {
	int ty, can1, can2, can3;
};
signed main() {
	ios :: sync_with_stdio(false);
	cin >> T;
	ptwo[0] = pthree[0] = 1;
	for(int i = 1; i <= 62; ++i) ptwo[i] = ptwo[i - 1] * 2;
	for(int i = 1; i <= 38; ++i) pthree[i] = pthree[i - 1] * 3;
	while(T--) {
		cin >> n;
		int sum = 0;
		for(int i = 1; i <= n; ++i) {
			cin >> a[i];
			sum += a[i];
		}
		int P = 0, Q = 0;
		while(sum % 2 == 0) {
			sum /= 2;
			++P;
		}
		while(sum % 3 == 0) {
			sum /= 3;
			++Q;
		}
		// [0,P]x[0,Q]
		for(int i = 0; i <= P; ++i) {
			for(int j = 0; j <= Q; ++j) {
				id[i][j].clear();
				w[i][j] = ptwo[i] * pthree[j];
				rflow[i][j] = uflow[i][j] = sr[i][j] = sw[i][j] = 0;
			}
		}
		bool flag = true;
		for(int i = 1; i <= n; ++i) {
			int p = 0, q = 0;
			while(a[i] % 2 == 0) {
				a[i] /= 2;
				++p;
			}
			while(a[i] % 3 == 0) {
				a[i] /= 3;
				++q;
			}
			if(a[i] != sum || p > P || q > Q) {
				cout << "No\n";
				flag = false;
				break;
			}
			id[p][q].push_back(i);
		}
		if(flag == false) {
			continue;
		} 
		for(int i = 0; i <= P; ++i) {
			for(int j = 0; j <= Q; ++j) {
				int am = id[i][j].size();
				if(i == P && j == Q) {
					--am;
				}
				w[i][j] *= am;
			}
			for(int j = Q; j >= 0; --j) {
				if(j == Q) {
					sw[i][j] = w[i][j];
				}
				else {
					sw[i][j] = sw[i][j + 1] + w[i][j];
				}
			}
			tot[i] = (i > 0 ? tot[i - 1] : 0) + sw[i][0];
		}
		for(int i = 0; i <= P - 1; ++i) {
			for(int j = Q - 1; j >= 0; --j) {
				// sr is ix[j+1,Q] to right flow
				sr[i][j] = max(sr[i][j + 1], (i > 0 ? sr[i - 1][j] : 0) + sw[i][j + 1]);
				// sr is a multiple of ptwo[i+1]*pthree[j+1]
				sr[i][j] = (sr[i][j] + ptwo[i + 1] * pthree[j + 1] - 1) / (ptwo[i + 1] * pthree[j + 1]) * ptwo[i + 1] * pthree[j + 1];
			}
		}
		// recover rflow and uflow
		flag = true;
		for(int i = 0; i <= P - 1; ++i) {
			for(int j = 0; j <= Q; ++j) {
				rflow[i][j] = (j > 0 ? sr[i][j - 1] : tot[i]) - sr[i][j];
				if(rflow[i][j] < 0) {
					cout << "No\n";
					flag = false;
					break;
				}
			}
			if(flag == false) {
				break;
			}
		}
		if(flag == false) {
			continue;
		}
		for(int i = 0; i <= P; ++i) {
			for(int j = 0; j <= Q - 1; ++j) {
				uflow[i][j] = sr[i][j] - (i > 0 ? sr[i - 1][j] : 0) - sw[i][j + 1];
				if(uflow[i][j] < 0) {
					cout << "No\n";
					flag = false;
					break;
				}
			}
			if(flag == false) {
				break;
			}
		}
		if(flag == false) {
			continue;
		}
		cout << "Yes\n";
		vector <opera> op;
		for(int i = 0; i <= P; ++i) {
			for(int j = 0; j <= Q; ++j) {
				sort(id[i][j].begin(), id[i][j].end());
				int rop = rflow[i][j] / ptwo[i + 1] / pthree[j];
				int uop = uflow[i][j] / ptwo[i] / pthree[j + 1];
				for(int t = 1; t <= rop; ++t) {
					op.push_back((opera) {2, id[i][j][2 * t - 2], id[i][j][2 * t - 1], 0});
					id[i + 1][j].push_back(id[i][j][2 * t - 2]);
				}
				for(int t = 1; t <= uop; ++t) {
					op.push_back((opera) {3, id[i][j][2 * rop + 3 * t - 3], id[i][j][2 * rop + 3 * t - 2], id[i][j][2 * rop + 3 * t - 1]});
					id[i][j + 1].push_back(id[i][j][2 * rop + 3 * t - 3]);
				}
			}
		}
		cout << op.size() << '\n';
		for(int i = 0; i < op.size(); ++i) {
			if(op[i].ty == 2) {
				cout << 2 << " " << op[i].can1 << " " << op[i].can2 << '\n';
			}
			else {
				cout << 3 << " " << op[i].can1 << " " << op[i].can2 << " " << op[i].can3 << '\n';
			}
		}
	}
	return 0;
} 