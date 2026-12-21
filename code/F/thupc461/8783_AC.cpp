#include <bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 2e5 + 5;
int n, a[maxn];
int simp(int x) {
	while(x % 2 == 0)
		x /= 2;
	while(x % 3 == 0)
		x /= 3;
	return x;
}
int getk(int x, int p) {
	int cnt = 0;
	while(x % p == 0)
		x /= p, cnt++;
	return cnt;
}
vector<int> vec[65][65];
int trans[maxn];
void solve() {
	cin >> n;
	int s = 0;
	for (int i = 1; i <= n; i++)
		cin >> a[i], s += a[i];
	int d = simp(s);
	for (int i = 1; i <= n; i++) {
		if(a[i] % d != 0 || simp(a[i] / d) != 1) {
			cout << "No" << endl;
			return ;
		}
	}
//	cout << "adsf" << endl;
	int N = getk(s, 2), M = getk(s, 3);
	for (int i = 0; i <= 60; i++)
		for (int j = 0; j <= 60; j++)
			vec[i][j].clear();
	for (int i = 1; i <= n; i++) {
		int x = getk(a[i], 2), y = getk(a[i], 3);
		if(x > N || y > M) {
			cout << "No" << endl;
			return ;
		}
		vec[x][y].push_back(i);
	}
	vector<vector<int> > opt;
	for (int j = 0; j <= M; j++) {
		int nw = (j == M);
		for (int i = 0; i <= N; i++)
			trans[i] = 0;
		for (int i = N; i >= 0; i--) {
			if(nw <= vec[i][j].size()) {
				trans[i] = nw;
				int lim = (vec[i][j].size() - nw) % 3;
//				cout << lim << endl;
				if(lim != 0)
					nw = 2 * (3 - lim);
				else
					nw = 0;
			}
			else {
				trans[i] = nw;
				nw -= vec[i][j].size(); nw *= 2;
			}
//			cout << trans[i] << " " << nw << endl;
		}
		if(nw) {
			cout << "No" << endl;
			return ;
		}
//		for (int i = 0; i <= N; i++)
//			cout << vec[i][j].size() << " ";
//		cout << endl;
		for (int i = 0; i <= N; i++) {
//			cout << trans[i] << endl;
			while(trans[i] && !(i == N && j == M)) {
				trans[i] -= 2;
				vector<int> t; 
				t.push_back(vec[i][j].back()); vec[i][j].pop_back();
				t.push_back(vec[i][j].back()); vec[i][j].pop_back();
				opt.push_back(t);
				vec[i + 1][j].push_back(min(t[0], t[1]));
			}
			if(j != M) {
				while(vec[i][j].size()) {
					vector<int> t;
					t.push_back(vec[i][j].back()); vec[i][j].pop_back();
					t.push_back(vec[i][j].back()); vec[i][j].pop_back();
					t.push_back(vec[i][j].back()); vec[i][j].pop_back();
					opt.push_back(t);
					vec[i][j + 1].push_back(min(t[0], min(t[1], t[2])));
				}
			}
		}
	}
	cout << "Yes" << endl;
	cout << opt.size() << endl;
	for (int i = 0; i < opt.size(); i++) {
		cout << opt[i].size() << " ";
		for (int j = 0; j < opt[i].size(); j++)
			cout << opt[i][j] << " ";
		cout << endl;
	}
}
signed main() {
	int T; cin >> T;
	while(T--)
		solve();
	return 0;
}
/*
2
7
1 1 1
3 3
9 9
*/