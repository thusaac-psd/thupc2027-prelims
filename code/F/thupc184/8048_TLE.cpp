#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e5 + 5;

int n;
ll a[N];
map<ll, int> cnt;
map<ll, pair<int, int> > plan;

bool check(ll x){
	while(x % 2 == 0) x /= 2;
	while(x % 3 == 0) x /= 3;
	return x == 1;
}

bool dfs(){
	if(cnt.size() == 1 && cnt.begin()->second == 1) return 1;
	ll v = cnt.begin()->first;
	int c = cnt.begin()->second;
	if(c == 1) return 0;
	for(int i = 0 ; i <= c / 3 ; i ++){
		int rem = c - 3 * i;
		if(rem % 2 != 0) continue;
		int j = rem / 2;
		cnt.erase(v);
		if(i > 0) cnt[3 * v] += i;
		if(j > 0) cnt[2 * v] += j;
		plan[v] = {i, j};
		if(dfs()) return 1;
		if(i > 0){
			cnt[3 * v] -= i;
			if(cnt[3 * v] == 0) cnt.erase(3 * v);
		}
		if(j > 0){
			cnt[2 * v] -= j;
			if(cnt[2 * v] == 0) cnt.erase(2 * v);
		}
		cnt[v] = c;
		plan.erase(v);
	}
	return 0;
}

void solve(){
	cin >> n;
	cnt.clear();
	plan.clear();
	ll sum = 0;
	for(int i = 1 ; i <= n ; i ++){
		cin >> a[i];
		cnt[a[i]] ++;
		sum += a[i];
	}
	if(!check(sum)){
		cout << "No\n";
		return ;
	}
	if(!dfs()){
		cout << "No\n";
		return ;
	}
	cout << "Yes\n";
	map<ll, priority_queue<int, vector<int>, greater<int> > > pq;
	for(int i = 1 ; i <= n ; i ++){
		pq[a[i]].push(i);
	}
	vector<vector<int> > ops;
	for(auto tmp = plan.begin() ; tmp != plan.end() ; tmp ++){
		ll v = tmp->first;
		int i = tmp->second.first;
		int j = tmp->second.second;
		for(int k = 0 ; k < i ; k ++){
			int id1 = pq[v].top();
			pq[v].pop();
			int id2 = pq[v].top();
			pq[v].pop();
			int id3 = pq[v].top();
			pq[v].pop();
			int mn = min(id1, min(id2, id3));
			ops.push_back({id1, id2, id3});
			pq[3 * v].push(mn);
		}
		for(int k = 0 ; k < j ; k ++){
			int id1 = pq[v].top();
			pq[v].pop();
			int id2 = pq[v].top();
			pq[v].pop();
			int id3 = pq[v].top();
			pq[v].pop();
			int mn = min(id1, id2);
			ops.push_back({id1, id2});
			pq[2 * v].push(mn);
		}
	}
	cout << ops.size() << '\n';
	for(auto &op : ops){
		cout << op.size();
		for(int id : op) cout << " " << id;
		cout << '\n';
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T --) solve();
}