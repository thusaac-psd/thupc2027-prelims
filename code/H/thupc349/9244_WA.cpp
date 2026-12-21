#include<bits/stdc++.h>
using namespace std;

const int N = 2e6+10;
int n, a[N], rp[N][2];
long long vx[N][2], ans, w[N];

vector<int> mp[N];

void dfs(int x,int fa){
	rp[x][0] = rp[x][1] = 0;
	vx[x][0] = vx[x][1] = 0;
	w[x] = a[x]-a[fa];
	if(a[x] >= 0) vx[x][0] = a[x];
	else vx[x][1] = -a[x];
	for(auto v : mp[x]){
		if(v == fa) continue;
		dfs(v,x);
		if(vx[x][0] <= vx[v][0]) rp[x][0] = v;
		vx[x][0] = max(vx[v][0],vx[x][0]);
		if(vx[x][1] <= vx[v][1]) rp[x][1] = v;
		vx[x][1] = max(vx[v][1],vx[x][1]);
	}
	if(w[x] < 0) vx[x][0] -= w[x];
	else vx[x][1] += w[x];
}
/*
v1表示下面+的总和
v0表示下面-的总和
*/

void work(int x,int fa,long long w0,long long w1){
	// cout << x << " " << fa << " " << w0 << " " << w1 << " " << vx[x][0] << " " << vx[x][1] << endl;
	// cout << rp[x][0] << " " << rp[x][1] << endl;
	// if(x==0) return;

	// if(vx[x][0] <= w0 && vx[x][1] <= w1) return;

	if(rp[x][0] == 0){
		if(w[x] >= 0){
			w[x] -= w1;
			ans += w[x];
			return;
		}
		if(w[x] <= 0){
			w[x] += w0;
			ans -= w[x];
			return;
		}
		return;
	}

	if(vx[rp[x][0]][0] <= w0){
		long long V = w0-vx[rp[x][0]][0];
		w[x] += V;
		ans += abs(w[x]);
		return;
	}
	if(vx[rp[x][1]][1] <= w1){
		long long V = w1-vx[rp[x][1]][1];
		w[x] -= V;
		ans += abs(w[x]);
		return;
	}

	long long lv0 = 0;
	for(auto v : mp[x]){
		if(v == fa || v == rp[x][0]) continue; 
		lv0 = max(lv0,vx[v][0]);
	}
	lv0 -= w0;
	lv0 = max(lv0,0ll);
	long long lv1 = 0;
	for(auto v : mp[x]){
		if(v == fa || v == rp[x][1]) continue; 
		lv1 = max(lv1,vx[v][1]);
	}
	lv1 -= w1;
	lv1 = max(lv1,0ll);
	// cout << lv0 << " " << lv1 << endl;
	ans += (lv0+lv1);
	w[x] = w[x]+lv1-lv0;
	w0 += lv0;
	w1 += lv1;
	ans += abs(w[x]);
	if(w[x] > 0) w0 += w[x];
	else w1 += -w[x];
	work(rp[x][0],x,w0,w1);
}

signed main(){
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
		dfs(1,0);

		// for(int i = 1; i <= n; i++) cout << vx[i][0] << " " << vx[i][1] << endl;

		work(1,0,0,0);

		cout << ans << endl;
		ans = 0;

	// cout << endl;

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


1
4
0 1 1 1
1 2
1 3
1 4

*/