#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
set<int> st[2];
vector<int> ans;
void change(int x){
	int t = !st[0].count(x);
	st[t].erase(x);
	st[t ^ 1].insert(x);
}
void solve(){
	st[0].clear();
	st[1].clear();
	ans.clear();
	int n; cin >> n;
	string s; cin >> s;
	s = " " + s;
	for(int i = 1;i <= n;i++) st[0].insert(i);
	for(int i = 1;i <= n;i++){
		int now = !st[0].count(i);
		if(now == s[i] - '0') continue;
		auto cur = st[now];
		auto it = cur.upper_bound(i);
		int op = -1;
		if(it != cur.end()) op = *it;
		else{
			if(*cur.begin() == i) op = i;
			else{
				cout << -1 << "\n";
				return;
			}
		}
		ans.pb(op);
		change(op);
		auto itt = cur.find(op);
		int l = -1,r = -1;
		if(itt != cur.begin()) change(*prev(itt));
		if(next(itt) != cur.end()) change(*next(itt));
	}
	if(ans.size() >= n) cout << -1 << "\n";
	else{
		cout << ans.size() << "\n";
		for(auto i : ans) cout << i << " ";
		cout << "\n";
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int tid,T = 1; cin >> T;
	while(T--) solve();
	return 0;
}