#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
set<int> st[2];
vector<int> ans;
void change(int x){
	int t = st[1].count(x);
	st[t].erase(x);
	st[!t].insert(x);
}
void solve(){
	st[0].clear();
	st[1].clear();
	ans.clear();
	int n; cin >> n;
	string s; cin >> s;
	s = " " + s;
	int cnt = 0;
	for(int i = 1;i <= n;i++){
		st[0].insert(i);
		if(s[i] == '1') cnt++;
	}
	if(cnt % 2 == 1){
		cout << -1 << "\n";
		return;
	}
	for(int i = 1;i <= n;i++){
		int now = st[1].count(i);
		if(now == s[i] - '0') continue;
		auto &cur = st[now];
		auto it = cur.find(i);
		int p = -1,q = -1,op = -1;
		auto itp = next(it);
		if(itp != cur.end()){
			p = *itp;
			auto itq = next(itp);
			if(itq != cur.end()) q = *itq;
		}
		if(it == cur.begin()){
			if(p == -1 || q == -1) op = i;
			else{
				if(st[1].count(q) != s[q] - '0') op = p;
				else op = i;
			}
		}else{
			if(p != -1) op = p;
			else{
				cout << -1 << "\n";
				return;
			}
		}
		ans.pb(op);
		auto itt = st[st[1].count(op)].find(op);
		if(itt != st[st[1].count(op)].begin()) change(*prev(itt));
		if(next(itt) != st[st[1].count(op)].end()) change(*next(itt));
		change(op);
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