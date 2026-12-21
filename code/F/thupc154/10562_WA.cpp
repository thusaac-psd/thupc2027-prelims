#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,a[200010]; vector<int> g[62][42];
void solve() {
	cin >> n; int pp = 0;
	for(int i = 0; i <= 60; i++) for(int j = 0; j <= 40; j++) g[i][j].clear();
	int ss = 0; for(int i = 1; i <= n; i++) {
		cin >> a[i]; ss += a[i]; int qq = a[i],x = 0,y = 0;
		while(qq%2==0) qq /= 2,x++;
		while(qq%3==0) qq /= 3,y++; g[x][y].push_back(i);
		if(!pp) pp = qq; else if(pp != qq) {puts("No"); return ;}
	}
	int x = 0,y = 0;
	while(ss%2==0) ss /= 2,x++;
	while(ss%3==0) ss /= 3,y++; if(ss != pp) {puts("No"); return ;}
	vector<vector<int> > inf;
	for(int i = 0; i <= x; i++) {
		for(int j = 0; j <= y; j++) {
			if(g[i][j].size() == 1) {
				if(i == x && j == y) break;
				puts("No"); return ;
			}
			if(!g[i][j].size()) continue;
			int R = g[i][j].size()%3; if(R) R ^= 3;
			int D = (g[i][j].size()-2*R)/3;
			if(i < x) {
				while(R--) {
					assert(g[i][j].size()>=2);
					int x = g[i][j].back(); g[i][j].pop_back();
					int y = g[i][j].back(); g[i][j].pop_back();
					inf.push_back({x,y});
					g[i+1][j].push_back(min(x,y));
				}
			}
			if(j < y) {
				while(D--) {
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