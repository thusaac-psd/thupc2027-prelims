#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define int i64
int n;
i64 sum = 0;
int nwsize = 0; // temporory size
vector<int> a;
unordered_map<i64,int> mp;
vector<pair<i64,int>> op;
vector<pair<i64,int>> logop;
bool dfs(i64 nw){
	// cout << nw << endl;
	if(mp[nw]){
		mp[nw]--;
		// cout << "used " << nw << " , current " << mp[nw] << endl;
		logop.push_back({nw,-1});
		return 1;
	}
	if(nw % 2 && nw % 3){
		return 0;
	}
	int befsize = op.size() , beflog = logop.size();
	if(nw % 2 == 0){
		// cout << nw << " try 2\n";
		bool f = 1;
		int cnt = 0;
		for(int i = 0; i < 2; i ++){
			if(!dfs(nw / 2)){
				f = 0;
				break ;
			}
		}
		if(f){
			op.push_back({nw/2,2});
			// mp[nw]++;
			// logop.push_back({nw,1});
			return 1;
		}
		else{
			while(op.size() > befsize) op.pop_back();
			while(logop.size() > beflog){
				auto [x , cnt] = logop.back();
				mp[x] -= cnt;
				logop.pop_back();
			}
		}
	}
	if(nw % 3 == 0){
		// cout << nw << " try 3\n";
		bool f = 1;
		int cnt = 0;
		for(int i = 0; i < 3; i ++){
			// cout << "i: " << i << endl;
			if(!dfs(nw / 3)){
				f = 0;
				break ;
			}
		}
		if(f){
			op.push_back({nw/3,3});
			// mp[nw]++;
			// logop.push_back({nw,1});
			return 1;
		}
		else{
			while(op.size() > befsize) op.pop_back();
			while(logop.size() > beflog){
				auto [x , cnt] = logop.back();
				mp[x] -= cnt;
				logop.pop_back();
			}
		}
	}
	return 0;
}
void rec(){
	unordered_map<i64,vector<int>> mp;
	for(int i = 1; i <= n; i++){
		mp[a[i]].push_back(i);
	}
	// reverse(op.begin(),op.end());
	for(auto &[num , cnt] : op){
		// cout << "de:" << num << ' ' << cnt << endl;
		cout << cnt << ' ';
		int otmp[3];
		for(int i = 0; i < cnt; i++){
			otmp[i] = mp[num].back();
			mp[num].pop_back();
		}
		// reverse(otmp,otmp+cnt);
		mp[num*cnt].push_back(otmp[0]);
		for(int i = 0; i < cnt; i++){
			cout << otmp[i] << ' ';
		}
		cout << "\n";
	}
}
void solve(){
	cin >> n;
	nwsize = n;
	sum = 0;
	op.clear();
	logop.clear();
	a = vector<int>(n + 1);
	mp.clear();
	for(int i = 1; i <= n; i++){
		cin >> a[i];
		sum += a[i];
		mp[a[i]]++;
	}
	if(n == 1){
		cout << "yes\n";
		return ;
	}
	if(dfs(sum)){
		cout << "yes\n";
		cout << op.size() << '\n';
		// cout.flush();
		rec();
	}else{
		cout << "no\n";
	}
}
signed main(){
	// freopen("test.in","r",stdin);
	op.reserve(500000);
	logop.reserve(500000);
	mp.reserve(500000);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
}