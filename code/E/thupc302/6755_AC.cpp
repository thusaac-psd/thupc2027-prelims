#include<bits/stdc++.h>
using namespace std;
int main(){
	//https://codeforces.com/contest/2261/submission/395029919
	int n;
	cin >> n;
	vector<pair<int, int> > ans; 
	if (n <= 3){
		for (int i = 1; i <= n - 1; ++i)
			ans.push_back({i, i});
	}
	else if (n == 4){
		ans.push_back({1, 2});
		ans.push_back({2, 3});
	}
	else{
		ans.push_back({1, 2});
		for (int i = 2; i <= n; i += 2){
			if (i + 2 < n)
				ans.push_back({i, i + 2});
		}
		if (n % 2 == 0)
			ans.push_back({n - 2, n - 1});
		else
			ans.push_back({n - 1, n});
	}
	int m = ans.size();
	cout << ans.size() << endl;
	cout.flush();
	for (auto e : ans){
		cout << e.first << ' ' << e.second << endl;
		cout.flush();
	}
	string s;
	cin >> s;
	set<int> pos;
	bool found = false;
	for (int i = 0; i < m; ++i){
		if (s[i] == '0')
			continue;
		int l = ans[i].first;
		int r = ans[i].second; 
		if (!found){
			found = true;
			for (int i = l; i <= r; ++i)
				pos.insert(i);
		}
		else{
			for (auto it = pos.begin(); it != pos.end();){
				if (*it < l || *it > r)
					it = pos.erase(it);
				else
					++it;
			}
		}
	}
	for (int i = 0; i < m; ++i){
		if (s[i] == '1')
			continue;
		int l = ans[i].first;
		int r = ans[i].second;
		for (auto it = pos.begin(); it != pos.end();){
			if (*it >= l && *it <= r)
				it = pos.erase(it);
			else
				++it;
		}
	}
	if (!pos.empty())
		cout << *pos.begin() << endl;
	else
		cout << n << endl;
	cout.flush();
}