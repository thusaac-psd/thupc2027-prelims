#include<bits/stdc++.h>
using namespace std;

const int N = 2e6+10;
int n, a[N];
long long nowans, nowp;

vector<int> mp[N];

void dfs(int x,int fa,long long w){
	// cout << x << endl;
	w += abs(a[x]-a[fa]);
	if(w + abs(a[x]) >= nowans) {nowp = x;nowans = w+abs(a[x]);}
	for(auto v : mp[x]){
		if(v == fa) continue;
		dfs(v,x,w);
	}
}

signed main(){
	// freopen("H.in","r",stdin);
	// freopen("H.out","w",stdout);
	int T;
	cin >> T;
	while(T--){
		cin >> n;
		for(int i = 1; i <= n; i++)
			cin >> a[i];
		for(int i = 1; i < n; i++){
			int u, v;
			cin >> u >> v;
			mp[u].push_back(v);
			mp[v].push_back(u);
		}
		nowp = 0;
		nowans = -1e18;
		dfs(1,0,0);
		// cout << nowp << endl;
		dfs(nowp,0,0);
		cout << nowans/2 << "\n";

		for(int i = 1; i <= n; i++) vector<int>().swap(mp[i]);
	}
}
/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

*/