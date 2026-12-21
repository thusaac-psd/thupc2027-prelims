#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e5 + 5;
int n;
ll a[N];
map<ll, int> cnt;
map<ll, pair<int, int> > plan;

int ccnt, ops[N][3], type[N];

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
	int st = c % 2;
	for(int i = st ; i <= c / 3 ; i += 2){
		int rem = c - 3 * i;
		int j = rem / 2;
		cnt.erase(v);
		if(i > 0) cnt[3 * v] += i;
		if(j > 0) cnt[2 * v] += j;
		if(dfs()){
			plan[v] = {i, j};
			return 1;
		}
		if(i > 0){
			cnt[3 * v] -= i;
			if(cnt[3 * v] == 0) cnt.erase(3 * v);
		}
		if(j > 0){
			cnt[2 * v] -= j;
			if(cnt[2 * v] == 0) cnt.erase(2 * v);
		}
		cnt[v] = c;
	}
	return 0;
}

void solve(){
	cin >> n;
	cnt.clear();
	plan.clear();
	ccnt = 0;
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
	map<ll, vector<int> > pos;
	for(int i = 1 ; i <= n ; i ++){
		pos[a[i]].push_back(i);
	}
	for(auto tmp = plan.begin() ; tmp != plan.end() ; tmp ++){
		ll v = tmp->first;
		int i = tmp->second.first;
		int j = tmp->second.second;
		for(int k = 0 ; k < i ; k ++){
			int id1 = pos[v].back();
			pos[v].pop_back();
			int id2 = pos[v].back();
			pos[v].pop_back();
			int id3 = pos[v].back();
			pos[v].pop_back();
			int mn = min(id1, min(id2, id3));
			ccnt ++;
			type[ccnt] = 3;
			int arr[3] = {id1, id2, id3};
			sort(arr, arr + 3);
			ops[ccnt][0] = arr[0];
			ops[ccnt][1] = arr[1];
			ops[ccnt][2] = arr[2];
			pos[3 * v].push_back(mn);
		}
		for(int k = 0 ; k < j ; k ++){
			int id1 = pos[v].back();
			pos[v].pop_back();
			int id2 = pos[v].back();
			pos[v].pop_back();
			int mn = min(id1, id2);
			ccnt ++;
			type[ccnt] = 2;
			if(id1 > id2) swap(id1, id2);
			ops[ccnt][0] = id1;
			ops[ccnt][1] = id2;
			pos[2 * v].push_back(mn);
		}
	}
	cout << ccnt << '\n';
	for(int k = 1 ; k <= ccnt ; k ++){
		if(type[k] == 3){
			cout << "3" << " " << ops[k][0] << " " << ops[k][1] << " " << ops[k][2] << '\n';
		}
		else{
			cout << "2" << " " << ops[k][0] << " " << ops[k][1] << '\n';
		}
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T --) solve();
	return 0; 
}