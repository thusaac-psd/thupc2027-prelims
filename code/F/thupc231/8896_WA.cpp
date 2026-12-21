#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e5+9;
int n;
int a[N];
map<int,vector<int>> id;
vector<vector<int>> ops;

int cnt(int v){
	auto j = id.find(v);
	if(j == id.end()) return 0;
	return j->second.size();
}
int flex(int x){
	if(x == 0) return 1;
	return (x >= 6 && x != 7) ? 1 : 0;
}
void solve(){
	cin>>n;
	for(int i = 1;i <= n;i++) cin>>a[i];
	int co = a[1];
	while(co % 2 == 0) co /= 2;
	while(co % 3 == 0) co /= 3;
	int S = 0;
	bool ok = 1;
	for(int i = 1;i <= n;i++){
		int t = a[i];
		while(t % 2 == 0) t /= 2;
		while(t % 3 == 0) t /= 3;
		if(t != co) ok = 0;
		S += a[i] / co;
	}
	int t = S;
	while(t % 2 == 0) t /= 2;
	while(t % 3 == 0) t /= 3;
	if(t != 1) ok = 0;
	if(!ok){
		cout<<"No\n";
		return;
	}
	id.clear();
	ops.clear();
	for(int i = 1;i <= n;i++) id[a[i] / co].push_back(i);
	bool bad = 0;
	for(auto [W, v] : id){
		int c = v.size();
		if(W == S){
			if(c != 1) bad = 1;
			continue;
		}
		if(c == 1) bad = 1;
		if(c < 2) continue;
		int bx = 0,by = 0,bs = -1;
		for(int y = 0;3*y <= c;y++){
			if((c - 3*y) % 2) continue;
			int x = (c - 3*y) / 2;
			if(2*W > S && x) continue;
			if(3*W > S && y) continue;
			int c2 = x + cnt(2*W),c3 = y + cnt(3*W);
			bool g = 1;
			if(2*W <= S) g = (2*W == S) ? (c2 == 1) : (c2 != 1);
			if(g && W % 2 && 3*W <= S) g = (3*W == S) ? (c3 == 1) : (c3 != 1);
			if(!g) continue;
			int sc = flex(c2) + (W % 2 ? flex(c3) : 0);
			if(sc > bs || (sc == bs && y > by)){
				bs = sc;
				bx = x;
				by = y;
			}
		}
		if(bs < 0){
			bad = 1;
			break;
		}
		for(int k = 1;k <= bx;k++){
			int i1 = v.back();v.pop_back();
			int i2 = v.back();v.pop_back();
			ops.push_back({2,min(i1,i2),max(i1,i2)});
			id[2*W].push_back(min(i1,i2));
		}
		for(int k = 1;k <= by;k++){
			int i1 = v.back();v.pop_back();
			int i2 = v.back();v.pop_back();
			int i3 = v.back();v.pop_back();
			int mn = min({i1,i2,i3}),mx = max({i1,i2,i3});
			ops.push_back({3,mn,i1 + i2 + i3 - mn - mx,mx});
			id[3*W].push_back(mn);
		}
	}
	if(!bad && (int)id[S].size() != 1) bad = 1;
	if(bad){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n"<<ops.size()<<"\n";
	for(auto &op : ops){
		for(auto x : op) cout<<x<<" ";
		cout<<"\n";
	}
}
signed main(){
	cin.tie(0) -> sync_with_stdio(0);
	int T;cin>>T;
	while(T--) solve();
	return 0;
}
