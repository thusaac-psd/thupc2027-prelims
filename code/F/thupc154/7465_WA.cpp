#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,a[200010],cur[42],R[62][42],D[62][42],pre[42]; vector<int> g[62][42];
void solve() {
	cin >> n; int pp = 0;
	for(int i = 0; i <= 60; i++) for(int j = 0; j <= 40; j++) g[i][j].clear(),cur[j] = 0,D[i][j] = 0;
	int ss = 0; for(int i = 1; i <= n; i++) {
		cin >> a[i]; ss += a[i]; int qq = a[i],x = 0,y = 0;
		while(qq%2==0) qq /= 2,x++;
		while(qq%3==0) qq /= 3,y++; g[x][y].push_back(i);
		if(!pp) pp = qq; else if(pp != qq) {puts("No"); return ;}
	}
	int x = 0,y = 0;
	while(ss%2==0) ss /= 2,x++;
	while(ss%3==0) ss /= 3,y++; if(ss != pp) {puts("No"); return ;}
	cur[y] = 1;
	for(int i = x; i >= 0; i--) {
		//for(int j = 0; j <= y; j++) cout << cur[j] << ' '; cout << endl;
		for(int j = y; j >= 0; j--) {
			//cout << i << ' ' << j << endl;
			if(!g[i][j].size()) continue;
			int cc = g[i][j].size(); int pw = 1;
			pre[j-1] = 0; for(int k = j; k <= y; k++) {
				pre[k] = pre[k-1]+cur[k]*pw; pw = pw*3;
			} pw /= 3;
			for(int k = y; k >= j; k--) {
				if(cc <= pre[k-1]) {pw /= 3; continue;}
				int g = min(cur[k],(cc-pre[k-1]+pw-1)/pw);
				cur[k] -= g; cc -= g*pw; //cout << k << ' ' << g << ' ' << cur[k] << ' ' << cc << ' ' << pw << endl;
				for(int l = k-1; l >= j; l--) {D[i][l] += g; g *= 3;}
				if(cc <= 0) {cur[j] -= cc; break;} pw /= 3;
			} if(cc > 0) {puts("No"); return ;}
		} if(i) for(int j = y; j >= 0; j--) {R[i-1][j] = cur[j]; cur[j] *= 2;}
	}
	vector<vector<int> > inf;
	for(int i = 0; i <= x; i++) {
		for(int j = 0; j <= y; j++) {
			if(i < x) {
				while(R[i][j]--) {
					assert(g[i][j].size()>=2);
					int x = g[i][j].back(); g[i][j].pop_back();
					int y = g[i][j].back(); g[i][j].pop_back();
					inf.push_back({x,y});
					g[i+1][j].push_back(min(x,y));
				}
			}
			if(j < y) {
				while(D[i][j]--) {
					assert(g[i][j].size()>=3);
					int x = g[i][j].back(); g[i][j].pop_back();
					int y = g[i][j].back(); g[i][j].pop_back();
					int z = g[i][j].back(); g[i][j].pop_back();
					inf.push_back({x,y,z});
					g[i][j+1].push_back(min({x,y,z}));
				}
			}
		}
	}
	puts("Yes"); printf("%d\n",inf.size());
	for(auto v:inf) {printf("%d ",v.size()); sort(v.begin(),v.end()); for(auto s:v) printf("%d ",s); puts("");}
}
signed main() {
	cin.tie(0)->sync_with_stdio(false);
	int T; cin >> T; while(T--) solve();
	return 0;
}