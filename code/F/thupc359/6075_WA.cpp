#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 2e5 + 5; 

int n;
ll a[N];
bool flag = true;

struct Node1 {
	int id;
	ll val;
	bool operator < (const Node1 &x) const {
		if (val != x.val) return val > x.val;
		else return id > x.id;
	}
};

priority_queue<Node1> qu;
struct Node2 {
	int d;
	int op[3];
};
vector<Node2> ans;

void init() {
	while (!qu.empty()) qu.pop();
	ans.clear();
	flag = true;
} 
void solve() {
	
	init();
	
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		qu.push({i, a[i]});
	}
	
	while (qu.size() > 1) {	
		vector<int> id;

		ll val = qu.top().val;
		int cnt = 0, p = -1;
		
		
		while (!qu.empty() && val == qu.top().val) {
			id.push_back(qu.top().id);
			cnt++;
			qu.pop();
		}
		
		if (cnt == 1) {
			flag = false;
			break;
		}
		
		int op3 = cnt / 3 - (cnt % 3) % 2;
	
		for (int i = 1; i <= op3; i++) {
			
			qu.push({id[++p], 3 * val});
			
			int op[3];
			op[0] = id[p], op[1] = id[++p], op[2] = id[++p];
			
			ans.push_back({3, op[0], op[1], op[2]});
		}
		
		int op2 = (cnt - 3 * op3) / 2; 
		
		for (int i = 1; i <= op2; i++) {
			
			qu.push({id[++p], 2 * val});
			
			int op[2];
			op[0] = id[p], op[1] = id[++p];
			
			ans.push_back({2, op[0], op[1]});
		}
	}
	
	if (!flag) {
		cout << "No\n";
		return ; 
	}
	
	cout << "Yes\n";
	cout << ans.size() << "\n";
	for (auto c : ans) {
		cout << c.d << " ";
		for (int i = 0; i < c.d; i++) {
			cout << c.op[i] << " ";
		}
		cout << "\n";
	}
}

int main() {
	
	int t;
	cin >> t;
	
	while (t--) {
		solve();
	}
}
 