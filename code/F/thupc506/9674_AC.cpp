#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>

using namespace std;
typedef long long ll;
typedef pair<ll, int> pli;

const int N = 2e5 + 10, Vlg3 = 40;
int t, n, c2, c3, ans[N*3][4], z[N*3][4], pt[N*4], sz;
ll a[N], s; bool fg = 0;
vector<pli> g[Vlg3], vc1, vc2;
priority_queue<pli, vector<pli>, greater<pli> > vc3;

int p3(ll x){
	int res = 0;
	while(x % 3 == 0) res++, x /= 3;
	return res;
}

int main(){
	cin >> t;
	while(t--){
		cin >> n; s = c2 = c3 = fg = 0;
		for(int i = 1; i <= n; i++){
			cin >> a[i]; s += a[i];
		}
		ll tmp = s;
		while(tmp % 2 == 0) tmp /= 2, c2++;
		while(tmp % 3 == 0) tmp /= 3, c3++;
		int mx = 0;
		for(int i = 1; i <= n; i++){
			int p = p3(a[i]);
			mx = max(mx, p);
			g[p].push_back({a[i], i});
			pt[i] = i;
		}
		vc1.push_back({s, ++sz});
		for(int i = c3; i >= 0; i--){
			sort(g[i].begin(), g[i].end());
//			cout << i << '\n';
//			cout << "1--\n";
//			for(auto ed: g[i]) cout << ed.first << ' ' << ed.second << '\n';
//			cout << "2--\n";
//			for(auto ed: vc1) cout << ed.first << ' ' << ed.second << '\n';
//			cout << "---\n";
			int p1 = 0, p2 = 0;
			while(p1 < g[i].size() && (p2 < vc1.size() || vc3.size())){
				if(p2 >= vc1.size() || (vc3.size() && vc3.top() < vc1[p2])){
//					cout << vc3.top().first << ' ' << vc3.top().second << '\n';
					if(vc3.top().first < g[i][p1].first){
						vc2.push_back(vc3.top());
						vc3.pop();
					}
					else if(g[i][p1].first == vc3.top().first){
						z[vc3.top().second][0] = 1;
						z[vc3.top().second][1] = g[i][p1].second;
						p1++; vc3.pop();
					}
					else{
						ll val1 = vc3.top().first, val2 = g[i][p1].first;
						int p = vc3.top().second;
						vc3.pop();
						while(val1 > val2){
							if(val1&1){
								fg = 1; break;
							}
							z[p][0] = 2;
							z[p][1] = n+(++sz);
							vc3.push({val1/2, sz});
							z[p][2] = n+(++sz);
							p = sz;
							val1 /= 2;
						}
						if(fg) break;
						z[p][0] = 1;
						z[p][1] = g[i][p1].second;
						p1++; 
					}
				}
				else{
//					cout << vc1[p2].first << ' ' << vc1[p2].second << '\n';
					if(vc1[p2].first < g[i][p1].first){
						vc2.push_back(vc1[p2++]);
					}
					else if(g[i][p1].first == vc1[p2].first){
						z[vc1[p2].second][0] = 1;
						z[vc1[p2].second][1] = g[i][p1].second;
						p1++, p2++;
					}
					else{
						ll val1 = vc1[p2].first, val2 = g[i][p1].first;
						int p = vc1[p2].second;
						while(val1 > val2){
							if(val1&1){
								fg = 1; break;
							}
							z[p][0] = 2;
							z[p][1] = n+(++sz);
							vc3.push({val1/2, sz});
							z[p][2] = n+(++sz);
							p = sz;
							val1 /= 2;
						}
						if(fg) break;
						z[p][0] = 1;
						z[p][1] = g[i][p1].second;
						p1++, p2++;
					}
				} 
			}
			if(fg) break;
			if(p1 < g[i].size()) break;
			while(p2 < vc1.size()){
				vc2.push_back(vc1[p2++]);
			}
			while(vc3.size()){
				vc2.push_back(vc3.top());
				vc3.pop();
			}
			vc1.clear();
			for(auto ed: vc2){
				z[ed.second][0] = 3;
				for(int j = 1; j <= 3; j++){
					z[ed.second][j] = n+(++sz);
					vc1.push_back({ed.first/3, sz});
				}
			}
			vc2.clear();
			sort(vc1.begin(), vc1.end());
			if(vc1.size() > n) break;
		}
		int cnt = 0;
//		cout << sz << '\n';
		for(int i = sz; i >= 1; i--){
//			cout << i << ' ' << z[i][0] << '\n';
//			for(int j = 1; j <= z[i][0]; j++) cout << z[i][j] << ' ';
//			cout << '\n';
			for(int j = 1; j <= z[i][0]; j++) ans[i][j] = pt[z[i][j]];
			sort(ans[i] + 1, ans[i] + 1 + z[i][0]);
			pt[i+n] = ans[i][1]; ans[i][0] = z[i][0];
			if(ans[i][0] > 1) cnt++;
		}
		if(vc1.empty() && mx <= c3){
			cout << "Yes\n";
			cout << cnt << '\n';
			for(int i = sz; i >= 1; i--){
				if(ans[i][0] > 1){
					for(int j = 0; j <= ans[i][0]; j++) cout << ans[i][j] << ' ';
					cout << '\n';
				}
			}
		}
		else{
			cout << "No\n";
		}
		for(int i = 0; i <= mx; i++) g[i].clear();
		for(int i = 1; i <= sz; i++){
			for(int j = 0; j < 4; j++) ans[i][j] = z[i][j] = 0;
		}
		for(int i = 1; i <= sz+n; i++) pt[i] = 0;
		sz = 0; vc1.clear(); vc2.clear();
		while(vc3.size()) vc3.pop();
	}
	return 0;
}
